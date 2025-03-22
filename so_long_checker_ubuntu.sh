#!/bin/bash

# Couleurs
RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
BLUE="\033[0;34m"
MAGENTA="\033[0;35m"
CYAN="\033[0;36m"
BOLD="\033[1m"
RESET="\033[0m"

# Création d'un dossier temporaire
TMP_DIR=$(mktemp -d)
VALID_MAPS_DIR="$TMP_DIR/valid_maps"
INVALID_MAPS_DIR="$TMP_DIR/invalid_maps"
VALGRIND_LOGS="$TMP_DIR/valgrind_logs"
mkdir -p "$VALID_MAPS_DIR" "$INVALID_MAPS_DIR" "$VALGRIND_LOGS"

# Fonction d'aide pour afficher les résultats
print_header() {
    printf "\n${BOLD}${BLUE}%s${RESET}\n" "$1"
    printf "%0.s=" $(seq 1 60)
    printf "\n"
}

print_subheader() {
    printf "\n${BOLD}${MAGENTA}%s${RESET}\n" "$1"
    printf "%0.s-" $(seq 1 50)
    printf "\n"
}

print_success() {
    printf "${GREEN}✓ %s${RESET}\n" "$1"
}

print_error() {
    printf "${RED}✗ %s${RESET}\n" "$1"
}

print_warning() {
    printf "${YELLOW}! %s${RESET}\n" "$1"
}

print_info() {
    printf "${CYAN}ℹ %s${RESET}\n" "$1"
}

# Vérification de la présence de valgrind
check_valgrind() {
    if ! command -v valgrind &> /dev/null; then
        print_error "Valgrind n'est pas installé. Installation..."
        sudo apt-get update > /dev/null 2>&1
        sudo apt-get install -y valgrind > /dev/null 2>&1
        if ! command -v valgrind &> /dev/null; then
            print_error "Échec de l'installation de valgrind. Vérifiez votre connexion Internet et les droits sudo."
            return 1
        else
            print_success "Valgrind installé avec succès"
        fi
    else
        print_success "Valgrind est déjà installé"
    fi
    return 0
}

# Fonction pour lancer valgrind et analyser les résultats
run_valgrind_test() {
    local test_name="$1"
    local command="$2"
    local log_file="$VALGRIND_LOGS/${test_name}.log"
    
    print_info "Exécution de valgrind pour $test_name..."
    
    # Ajouter un timeout pour éviter que le programme ne s'exécute indéfiniment
    timeout 10s valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes \
        --verbose --log-file="$log_file" $command >/dev/null 2>&1
    
    local exit_code=$?
    
    # Vérifie si le programme a dépassé le timeout
    if [ $exit_code -eq 124 ]; then
        print_warning "Le programme a dépassé le délai d'attente (10s). Vérifiez les blocages potentiels."
        return 1
    fi
    
    # Analyse des résultats
    local definitely_lost=$(grep "definitely lost:" "$log_file" | grep -oP '\d+,?\d*(?= bytes)')
    local indirectly_lost=$(grep "indirectly lost:" "$log_file" | grep -oP '\d+,?\d*(?= bytes)')
    local possibly_lost=$(grep "possibly lost:" "$log_file" | grep -oP '\d+,?\d*(?= bytes)')
    local invalid_reads=$(grep -c "Invalid read" "$log_file")
    local invalid_writes=$(grep -c "Invalid write" "$log_file")
    local use_after_free=$(grep -c "Address .* is .* after free" "$log_file")
    local uninit_values=$(grep -c "Use of uninitialised value" "$log_file")
    
    # Supprime les virgules des nombres (format européen)
    definitely_lost=${definitely_lost//,/}
    indirectly_lost=${indirectly_lost//,/}
    possibly_lost=${possibly_lost//,/}
    
    # Si aucune valeur n'est trouvée, définir à 0
    [ -z "$definitely_lost" ] && definitely_lost=0
    [ -z "$indirectly_lost" ] && indirectly_lost=0
    [ -z "$possibly_lost" ] && possibly_lost=0
    
    # Affiche les résultats
    if [ "$definitely_lost" -eq 0 ] && [ "$indirectly_lost" -eq 0 ] && [ "$invalid_reads" -eq 0 ] && [ "$invalid_writes" -eq 0 ] && [ "$use_after_free" -eq 0 ] && [ "$uninit_values" -eq 0 ]; then
        print_success "Aucun problème mémoire critique détecté pour $test_name"
    else
        print_warning "Problèmes de mémoire détectés pour $test_name:"
        [ "$definitely_lost" -gt 0 ] && print_error "  - Fuites certaines: $definitely_lost bytes"
        [ "$indirectly_lost" -gt 0 ] && print_error "  - Fuites indirectes: $indirectly_lost bytes"
        [ "$possibly_lost" -gt 0 ] && print_warning "  - Fuites possibles: $possibly_lost bytes"
        [ "$invalid_reads" -gt 0 ] && print_error "  - Lectures invalides: $invalid_reads"
        [ "$invalid_writes" -gt 0 ] && print_error "  - Écritures invalides: $invalid_writes"
        [ "$use_after_free" -gt 0 ] && print_error "  - Utilisation après libération: $use_after_free"
        [ "$uninit_values" -gt 0 ] && print_error "  - Valeurs non initialisées: $uninit_values"
        print_info "  Consultez le fichier log pour plus de détails: $log_file"
    fi
    
    # Vérification des erreurs liées aux descripteurs de fichiers
    local fd_leaks=$(grep -c "Open file descriptor" "$log_file")
    if [ "$fd_leaks" -gt 0 ]; then
        print_error "  - Descripteurs de fichier non fermés: $fd_leaks"
    fi
    
    return 0
}

# Vérification préliminaire
print_header "VÉRIFICATION PRÉLIMINAIRE"

# Vérification de la présence du Makefile
if [ -f "Makefile" ]; then
    print_success "Makefile trouvé"
else
    print_error "Makefile non trouvé"
    exit 1
fi

# Vérification de la compilation
printf "Compilation du projet... "
make re > /dev/null 2>&1
if [ $? -eq 0 ]; then
    print_success "Compilation réussie"
else
    print_error "Erreur de compilation"
    exit 1
fi

# Vérification de la présence de l'exécutable
if [ -f "so_long" ]; then
    print_success "Exécutable so_long trouvé"
else
    print_error "Exécutable so_long non trouvé"
    exit 1
fi

# Vérification des flags de compilation dans le Makefile
if grep -q -- "-Wall -Wextra -Werror" Makefile; then
    print_success "Flags de compilation standards trouvés"
else
    print_warning "Les flags -Wall -Wextra -Werror pourraient ne pas être utilisés"
fi

# Vérification de la norme (si norminette est installé)
if command -v norminette &> /dev/null; then
    print_info "Vérification de la norme..."
    norm_errors=$(norminette *.c *.h 2>&1 | grep -v "OK!" | wc -l)
    if [ "$norm_errors" -eq 0 ]; then
        print_success "Le code respecte la norme"
    else
        print_warning "Des erreurs de norme ont été détectées"
        norminette *.c *.h | grep -v "OK!"
    fi
else
    print_warning "norminette non trouvée, vérification de la norme ignorée"
fi

# Création des cartes de test
print_header "CRÉATION DES CARTES DE TEST"

# Cartes valides
cat > "$VALID_MAPS_DIR/map1.ber" << EOF
1111111111
1P00000C01
1000000001
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$VALID_MAPS_DIR/map2.ber" << EOF
1111111111111111111111
1P000000000000000C0001
1000011111100000000001
1000100000100000000001
1000100000100000000001
1000111111100000000001
1000000000000000000001
1000000000000000000001
10000000C0000000000001
10000000C00000C0000001
1000000000000000000001
100000000000000000E001
1111111111111111111111
EOF

cat > "$VALID_MAPS_DIR/map3.ber" << EOF
111111
1P0C01
10E001
111111
EOF

# Pour tester une grande carte
cat > "$VALID_MAPS_DIR/map_large.ber" << EOF
1111111111111111111111111111111
1P0000000000000000000000000001
1011111111111111111111111111101
1010000000000000000000000000101
1010111111111111111111111110101
1010100000000000000000000010101
1010101111111111111111111010101
1010101000000000000000001010101
1010101011111111111111101010101
1010101010000000000000101010101
1010101010111111111110101010101
1010101010100000000010101010101
1010101010101111111010101010101
1010101010101000001010101010101
1010101010101011101010101010101
1010101010101010C01010101010101
1010101010101011101010101010101
1010101010101000001010101010101
1010101010101111111010101010101
1010101010100000000010101010101
1010101010111111111110101010101
1010101010000000000000101010101
1010101011111111111111101010101
1010101000000000000000001010101
1010101111111111111111111010101
1010100000000000000000000010101
1010111111111111111111111110101
1010000000000000000000000000101
1011111111111111111111111111101
10000000000000E0000000000000001
1111111111111111111111111111111
EOF

# Cartes invalides
cat > "$INVALID_MAPS_DIR/no_player.ber" << EOF
1111111111
1000000C01
1000000001
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/no_exit.ber" << EOF
1111111111
1P00000C01
1000000001
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000000001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/no_collectible.ber" << EOF
1111111111
1P00000001
1000000001
1000000001
1000000001
1000000001
1000000001
1000000001
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/not_rectangular.ber" << EOF
1111111111
1P00000C01
10000000011
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/open_map.ber" << EOF
1111111111
1P00000C01
1000000001
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000E00001
1111110111
EOF

cat > "$INVALID_MAPS_DIR/invalid_char.ber" << EOF
1111111111
1P00000C01
1000000001
100000C001
10000CX001
100000C001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/no_path.ber" << EOF
1111111111
1P00000C01
1111111101
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/multiple_players.ber" << EOF
1111111111
1P00000C01
1000P00001
100000C001
10000C0001
100000C001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/multiple_exits.ber" << EOF
1111111111
1P00000C01
1000000001
100000C001
10000C0001
10000EC001
1000000001
1000000C01
1000E00001
1111111111
EOF

cat > "$INVALID_MAPS_DIR/empty_file.ber" << EOF
EOF

cat > "$INVALID_MAPS_DIR/single_line.ber" << EOF
11111P1C1E11111
EOF

print_success "Cartes de test créées"

# Test des cartes valides
print_header "TEST DES CARTES VALIDES"

for map in "$VALID_MAPS_DIR"/*.ber; do
    map_name=$(basename "$map")
    print_subheader "Test de la carte $map_name"
    
    # Test si le programme démarre correctement
    ./so_long "$map" &
    PID=$!
    sleep 1
    
    # Vérifie si le processus est toujours en cours d'exécution
    if kill -0 $PID 2>/dev/null; then
        print_success "Le programme a démarré correctement"
        # Tue le processus
        kill $PID
        sleep 1
        # S'assure que le processus est terminé
        if kill -0 $PID 2>/dev/null; then
            kill -9 $PID
            print_warning "Le programme a dû être forcé à se terminer"
        fi
    else
        print_error "Le programme a échoué au démarrage avec la carte $map_name"
    fi
done

# Test des cartes invalides
print_header "TEST DES CARTES INVALIDES"

for map in "$INVALID_MAPS_DIR"/*.ber; do
    map_name=$(basename "$map")
    print_subheader "Test de la carte invalide $map_name"
    
    output=$(./so_long "$map" 2>&1)
    exit_code=$?
    
    if [ $exit_code -ne 0 ]; then
        print_success "Le programme a correctement détecté l'erreur (code: $exit_code)"
    else
        print_error "Le programme n'a pas détecté l'erreur dans $map_name"
    fi
    
    if [[ "$output" == *"Error"* ]] || [[ "$output" == *"error"* ]]; then
        print_success "Message d'erreur détecté: ${output:0:50}..."
    else
        print_warning "Pas de message d'erreur explicite: ${output:0:50}..."
    fi
done

# Test des arguments invalides
print_header "TEST DES ARGUMENTS INVALIDES"

# Test sans argument
print_subheader "Test sans argument"
output=$(./so_long 2>&1)
exit_code=$?
if [ $exit_code -ne 0 ]; then
    print_success "Le programme gère correctement l'absence d'argument"
else
    print_error "Le programme ne gère pas correctement l'absence d'argument"
fi

# Test avec un fichier inexistant
print_subheader "Test avec un fichier inexistant"
output=$(./so_long "fichier_inexistant.ber" 2>&1)
exit_code=$?
if [ $exit_code -ne 0 ]; then
    print_success "Le programme gère correctement un fichier inexistant"
else
    print_error "Le programme ne gère pas correctement un fichier inexistant"
fi

# Test avec extension incorrecte
print_subheader "Test avec extension incorrecte"
touch "$TMP_DIR/invalid_extension.txt"
output=$(./so_long "$TMP_DIR/invalid_extension.txt" 2>&1)
exit_code=$?
if [ $exit_code -ne 0 ]; then
    print_success "Le programme gère correctement une extension de fichier incorrecte"
else
    print_error "Le programme ne gère pas correctement une extension de fichier incorrecte"
fi

# Test avec plusieurs arguments
print_subheader "Test avec plusieurs arguments"
output=$(./so_long "$VALID_MAPS_DIR/map1.ber" "$VALID_MAPS_DIR/map2.ber" 2>&1)
exit_code=$?
if [ $exit_code -ne 0 ]; then
    print_success "Le programme gère correctement plusieurs arguments"
else
    print_warning "Le programme accepte plusieurs arguments (ce n'est pas nécessairement une erreur)"
fi

# Vérification des fuites mémoire avec valgrind
print_header "VÉRIFICATION DES FUITES MÉMOIRE AVEC VALGRIND"

# Vérification de la présence de valgrind
check_valgrind
valgrind_available=$?

if [ $valgrind_available -eq 0 ]; then
    print_subheader "Tests valgrind sur les cartes valides"
    
    # Test avec une petite carte valide
    run_valgrind_test "small_valid_map" "./so_long $VALID_MAPS_DIR/map3.ber"
    
    print_subheader "Tests valgrind sur les cartes invalides"
    
    # Test avec différentes cartes invalides
    run_valgrind_test "no_player" "./so_long $INVALID_MAPS_DIR/no_player.ber"
    run_valgrind_test "no_exit" "./so_long $INVALID_MAPS_DIR/no_exit.ber"
    run_valgrind_test "no_collectible" "./so_long $INVALID_MAPS_DIR/no_collectible.ber"
    run_valgrind_test "not_rectangular" "./so_long $INVALID_MAPS_DIR/not_rectangular.ber"
    run_valgrind_test "open_map" "./so_long $INVALID_MAPS_DIR/open_map.ber"
    run_valgrind_test "invalid_char" "./so_long $INVALID_MAPS_DIR/invalid_char.ber"
    
    print_subheader "Tests valgrind sur les arguments invalides"
    
    # Test avec différents arguments invalides
    run_valgrind_test "no_args" "./so_long"
    run_valgrind_test "nonexistent_file" "./so_long nonexistent_file.ber"
    run_valgrind_test "invalid_extension" "./so_long $TMP_DIR/invalid_extension.txt"
    
    print_info "Tous les logs valgrind sont disponibles dans $VALGRIND_LOGS"
else
    print_error "Valgrind n'est pas disponible, les tests de fuite mémoire ne seront pas effectués"
fi

# Vérifications supplémentaires
print_header "VÉRIFICATIONS SUPPLÉMENTAIRES"

# Vérification du contenu du projet
print_subheader "Contenu du projet"

# Vérification des fonctions interdites
print_info "Recherche de fonctions potentiellement interdites..."
forbidden_functions=("system" "fork" "execve" "pthread_create" "SDL_")
for func in "${forbidden_functions[@]}"; do
    if grep -r "$func(" --include="*.c" --include="*.h" . 2>/dev/null; then
        print_warning "La fonction potentiellement interdite '$func' a été trouvée dans le code"
    else
        print_success "Aucune utilisation de la fonction '$func' trouvée"
    fi
done

# Vérification de la présence des sprites
print_subheader "Sprites"
if [ -d "sprites" ] || [ -d "textures" ] || [ -d "assets" ]; then
    print_success "Dossier de ressources trouvé"
    
    # Compte le nombre de fichiers XPM ou PNG
    xpm_count=$(find . -name "*.xpm" | wc -l)
    png_count=$(find . -name "*.png" | wc -l)
    
    if [ $xpm_count -gt 0 ] || [ $png_count -gt 0 ]; then
        print_success "Fichiers de sprite trouvés ($xpm_count XPM, $png_count PNG)"
    else
        print_warning "Aucun fichier XPM ou PNG trouvé dans le projet"
    fi
else
    print_warning "Aucun dossier de ressources (sprites/textures/assets) trouvé"
fi

# Vérification BFS ou algorithme similaire
print_subheader "Validation du chemin"
if grep -r "bfs" --include="*.c" --include="*.h" . 2>/dev/null || grep -r "flood_fill" --include="*.c" --include="*.h" . 2>/dev/null || grep -r "path" --include="*.c" --include="*.h" . 2>/dev/null; then
    print_success "Implementation d'un algorithme de validation de chemin détectée"
else
    print_warning "Aucune implémentation claire d'un algorithme de validation de chemin trouvée"
    print_info "Vérifiez que le projet valide bien que tous les collectibles et la sortie sont accessibles"
fi

# Résumé
print_header "RÉSUMÉ"

print_info "Les points à vérifier manuellement :"
print_info "1. La fermeture du jeu avec la touche ESC"
print_info "2. La fermeture du jeu en cliquant sur la croix de la fenêtre"
print_info "3. Les mouvements du joueur avec les touches WASD ou flèches"
print_info "4. Le compteur de mouvements s'affiche correctement dans le terminal"
print_info "5. Le joueur peut ramasser des collectibles"
print_info "6. Le joueur ne peut pas traverser les murs"
print_info "7. Le joueur ne peut atteindre la sortie qu'après avoir ramassé tous les collectibles"
print_info "8. Vérifiez que l'affichage reste cohérent lors de la manipulation de la fenêtre"
print_info "9. Tous les points de la grille d'évaluation sont remplis"

# Logs valgrind
print_info "Les logs valgrind sont disponibles dans: $VALGRIND_LOGS"
print_info "N'hésitez pas à les consulter pour plus de détails sur d'éventuelles fuites mémoire"

# Nettoyage (commenter cette ligne si vous voulez conserver les fichiers temporaires)
# rm -rf "$TMP_DIR"

print_header "VÉRIFICATION TERMINÉE"