#!/bin/bash

# -------------------------------------------------------------------------
# so_long_checker.sh
# Un vérificateur complet pour le projet so_long de 42
# -------------------------------------------------------------------------

# Couleurs
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Compteurs
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Dossiers
MAPS_DIR="maps"
TEMP_DIR="so_long_checker_temp"

# ----------------------------------------------
# Fonctions utilitaires
# ----------------------------------------------

print_header() {
    echo -e "\n${CYAN}====================================================${NC}"
    echo -e "${CYAN}$1${NC}"
    echo -e "${CYAN}====================================================${NC}\n"
}

print_test() {
    TOTAL_TESTS=$((TOTAL_TESTS+1))
    echo -e "${BLUE}Test #$TOTAL_TESTS:${NC} $1"
}

print_success() {
    PASSED_TESTS=$((PASSED_TESTS+1))
    echo -e "${GREEN}✓ Succès:${NC} $1"
}

print_failure() {
    FAILED_TESTS=$((FAILED_TESTS+1))
    echo -e "${RED}✗ Échec:${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}⚠ Attention:${NC} $1"
}

print_info() {
    echo -e "${PURPLE}→ Info:${NC} $1"
}

print_summary() {
    echo -e "\n${CYAN}====================================================${NC}"
    echo -e "${CYAN}Résumé des tests${NC}"
    echo -e "${CYAN}====================================================${NC}"
    echo -e "Total des tests: $TOTAL_TESTS"
    echo -e "${GREEN}Tests réussis: $PASSED_TESTS${NC}"
    echo -e "${RED}Tests échoués: $FAILED_TESTS${NC}"
    
    if [ $FAILED_TESTS -eq 0 ]; then
        echo -e "\n${GREEN}Tous les tests ont réussi! 🎉${NC}"
    else
        echo -e "\n${RED}Certains tests ont échoué. Veuillez consulter les messages d'erreur.${NC}"
    fi
}

create_map() {
    local file_path="$TEMP_DIR/$1"
    mkdir -p "$TEMP_DIR"
    
    echo "$2" > "$file_path"
    echo "$file_path"
}

cleanup() {
    if [ -d "$TEMP_DIR" ]; then
        rm -rf "$TEMP_DIR"
    fi
}

# ----------------------------------------------
# Vérifications initiales
# ----------------------------------------------

check_prerequisites() {
    print_header "Vérification des prérequis"
    
    # Vérification de l'existence du binaire so_long
    print_test "Recherche du binaire so_long"
    if [ ! -f "./so_long" ]; then
        print_failure "Binaire so_long non trouvé. Veuillez le compiler."
        exit 1
    else
        print_success "Binaire so_long trouvé."
    fi
    
    # Vérification des permissions
    print_test "Vérification des permissions du binaire"
    if [ ! -x "./so_long" ]; then
        print_failure "Le binaire so_long n'a pas les permissions d'exécution."
        exit 1
    else
        print_success "Permissions d'exécution correctes."
    fi
    
    # Vérification de Valgrind
    print_test "Vérification de l'installation de Valgrind"
    if ! command -v valgrind &> /dev/null; then
        print_warning "Valgrind n'est pas installé. Les tests de mémoire seront ignorés."
        VALGRIND_INSTALLED=0
    else
        print_success "Valgrind est installé."
        VALGRIND_INSTALLED=1
    fi
    
    # Vérification du dossier de cartes
    print_test "Vérification du dossier de cartes"
    if [ ! -d "$MAPS_DIR" ]; then
        print_warning "Dossier de cartes '$MAPS_DIR' non trouvé. Création d'un dossier temporaire."
        mkdir -p "$MAPS_DIR"
    else
        print_success "Dossier de cartes trouvé."
    fi
    
    # Créer un dossier temporaire pour les tests
    mkdir -p "$TEMP_DIR"
}

# ----------------------------------------------
# Tests des arguments
# ----------------------------------------------

test_arguments() {
    print_header "Test des arguments"
    
    # Test sans arguments
    print_test "Exécution sans arguments"
    output=$(./so_long 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement l'absence d'arguments."
    else
        print_failure "Le programme devrait afficher une erreur quand aucun argument n'est fourni."
        print_info "Sortie: $output"
    fi
    
    # Test avec trop d'arguments
    print_test "Exécution avec trop d'arguments"
    output=$(./so_long "$MAPS_DIR/map1.ber" "argument_supplémentaire" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement le surplus d'arguments."
    else
        print_failure "Le programme devrait afficher une erreur quand trop d'arguments sont fournis."
        print_info "Sortie: $output"
    fi
    
    # Test avec fichier inexistant
    print_test "Exécution avec un fichier inexistant"
    output=$(./so_long "fichier_inexistant.ber" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les fichiers inexistants."
    else
        print_failure "Le programme devrait afficher une erreur quand le fichier n'existe pas."
        print_info "Sortie: $output"
    fi
    
    # Test avec extension incorrecte
    print_test "Exécution avec une extension incorrecte"
    temp_file=$(create_map "mauvaise_extension.txt" "1111\n1PE1\n1C01\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les fichiers avec une extension incorrecte."
    else
        print_failure "Le programme devrait afficher une erreur quand l'extension du fichier n'est pas .ber."
        print_info "Sortie: $output"
    fi
    
    # Test avec un fichier vide
    print_test "Exécution avec un fichier vide"
    temp_file=$(create_map "vide.ber" "")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les fichiers vides."
    else
        print_failure "Le programme devrait afficher une erreur quand le fichier est vide."
        print_info "Sortie: $output"
    fi
    
    # Test avec un fichier sans permission de lecture
    print_test "Exécution avec un fichier sans permission de lecture"
    temp_file=$(create_map "sans_permission.ber" "1111\n1PE1\n1C01\n1111")
    chmod -r "$temp_file"
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les fichiers sans permission de lecture."
    else
        print_failure "Le programme devrait afficher une erreur quand le fichier n'a pas les permissions de lecture."
        print_info "Sortie: $output"
    fi
    chmod +r "$temp_file"
}

# ----------------------------------------------
# Tests des cartes
# ----------------------------------------------

test_map_validation() {
    print_header "Test de validation des cartes"
    
    # Test avec une carte valide simple
    print_test "Carte valide simple"
    temp_file=$(create_map "valid_simple.ber" "1111\n1PE1\n1C01\n1111")
    
    if [ $VALGRIND_INSTALLED -eq 1 ]; then
        output=$(valgrind --leak-check=full --error-exitcode=1 ./so_long "$temp_file" 2>&1)
        valgrind_status=$?
        
        # Vérifier les fuites mémoire
        if [ $valgrind_status -eq 0 ]; then
            print_success "Pas de fuites mémoire détectées."
        else
            print_failure "Valgrind a détecté des fuites mémoire."
            echo "$output" | grep -A 5 "LEAK SUMMARY"
        fi
    else
        output=$(./so_long "$temp_file" 2>&1)
    fi
    
    # Le programme ne devrait pas afficher d'erreur pour une carte valide
    if ! echo "$output" | grep -q "Error"; then
        print_success "Le programme accepte une carte valide simple."
    else
        print_failure "Le programme affiche une erreur pour une carte valide simple."
        print_info "Sortie: $output"
    fi
    
    # Test avec une carte non rectangulaire
    print_test "Carte non rectangulaire"
    temp_file=$(create_map "non_rect.ber" "1111\n1PE1\n1C0\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les cartes non rectangulaires."
    else
        print_failure "Le programme devrait rejeter les cartes non rectangulaires."
        print_info "Sortie: $output"
    fi
    
    # Test sans joueur
    print_test "Carte sans joueur (P)"
    temp_file=$(create_map "no_player.ber" "1111\n1E01\n1C01\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement l'absence de joueur."
    else
        print_failure "Le programme devrait rejeter les cartes sans joueur."
        print_info "Sortie: $output"
    fi
    
    # Test avec plusieurs joueurs
    print_test "Carte avec plusieurs joueurs (P)"
    temp_file=$(create_map "multiple_players.ber" "1111\n1PE1\n1PC1\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les cartes avec plusieurs joueurs."
    else
        print_failure "Le programme devrait rejeter les cartes avec plusieurs joueurs."
        print_info "Sortie: $output"
    fi
    
    # Test sans sortie
    print_test "Carte sans sortie (E)"
    temp_file=$(create_map "no_exit.ber" "1111\n1P01\n1C01\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement l'absence de sortie."
    else
        print_failure "Le programme devrait rejeter les cartes sans sortie."
        print_info "Sortie: $output"
    fi
    
    # Test avec plusieurs sorties
    print_test "Carte avec plusieurs sorties (E)"
    temp_file=$(create_map "multiple_exits.ber" "1111\n1PE1\n1E01\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les cartes avec plusieurs sorties."
    else
        print_failure "Le programme devrait rejeter les cartes avec plusieurs sorties."
        print_info "Sortie: $output"
    fi
    
    # Test sans collectible
    print_test "Carte sans collectible (C)"
    temp_file=$(create_map "no_collectible.ber" "1111\n1PE1\n1001\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement l'absence de collectible."
    else
        print_failure "Le programme devrait rejeter les cartes sans collectible."
        print_info "Sortie: $output"
    fi
    
    # Test avec caractères invalides
    print_test "Carte avec caractères invalides"
    temp_file=$(create_map "invalid_chars.ber" "1111\n1PE1\n1X01\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les caractères invalides."
    else
        print_failure "Le programme devrait rejeter les cartes avec des caractères invalides."
        print_info "Sortie: $output"
    fi
    
    # Test avec murs incomplets
    print_test "Carte avec murs incomplets"
    temp_file=$(create_map "incomplete_walls.ber" "1111\n10E1\n1PC1\n1101")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les murs incomplets."
    else
        print_failure "Le programme devrait rejeter les cartes avec des murs incomplets."
        print_info "Sortie: $output"
    fi
    
    # Test avec collectible inaccessible
    print_test "Carte avec collectible inaccessible"
    temp_file=$(create_map "unreachable_collectible.ber" "11111\n1P0E1\n11111\n10C01\n11111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les collectibles inaccessibles."
    else
        print_failure "Le programme devrait rejeter les cartes avec des collectibles inaccessibles."
        print_info "Sortie: $output"
    fi
    
    # Test avec sortie inaccessible
    print_test "Carte avec sortie inaccessible"
    temp_file=$(create_map "unreachable_exit.ber" "11111\n1P0C1\n11111\n10E01\n11111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les sorties inaccessibles."
    else
        print_failure "Le programme devrait rejeter les cartes avec des sorties inaccessibles."
        print_info "Sortie: $output"
    fi
    
    # Test avec une carte très grande
    print_test "Carte très grande"
    large_map="$(printf '1%.0s' {1..100})\n"
    for i in {1..50}; do
        if [ $i -eq 1 ] || [ $i -eq 50 ]; then
            large_map+="$(printf '1%.0s' {1..100})\n"
        else
            if [ $i -eq 2 ]; then
                large_map+="1P$(printf '0%.0s' {1..97})1\n"
            elif [ $i -eq 25 ]; then
                large_map+="1$(printf '0%.0s' {1..48})C$(printf '0%.0s' {1..48})1\n"
            elif [ $i -eq 49 ]; then
                large_map+="1$(printf '0%.0s' {1..48})E$(printf '0%.0s' {1..48})1\n"
            else
                large_map+="1$(printf '0%.0s' {1..98})1\n"
            fi
        fi
    done
    temp_file=$(create_map "large_map.ber" "$large_map")
    
    output=$(timeout 10s ./so_long "$temp_file" 2>&1)
    timeout_status=$?
    
    if [ $timeout_status -eq 124 ]; then
        print_failure "Le programme a pris trop de temps pour traiter une carte très grande."
    elif ! echo "$output" | grep -q "Error"; then
        print_success "Le programme gère correctement les cartes très grandes."
    else
        print_failure "Le programme rejette une carte très grande valide."
        print_info "Sortie: $output"
    fi
    
    # Test avec un fichier trop grand
    print_test "Fichier très grand (100 Mo)"
    dd if=/dev/zero of="$TEMP_DIR/huge_file.ber" bs=1M count=100 2>/dev/null
    output=$(timeout 5s ./so_long "$TEMP_DIR/huge_file.ber" 2>&1)
    timeout_status=$?
    
    if [ $timeout_status -eq 124 ]; then
        print_failure "Le programme a pris trop de temps pour traiter un fichier très grand."
    elif echo "$output" | grep -q "Error"; then
        print_success "Le programme gère correctement les fichiers très grands."
    else
        print_failure "Le programme devrait rejeter les fichiers très grands invalides."
        print_info "Sortie: $output"
    fi
}

# ----------------------------------------------
# Tests de mémoire avancés
# ----------------------------------------------

test_memory_leaks() {
    if [ $VALGRIND_INSTALLED -eq 0 ]; then
        print_warning "Valgrind n'est pas installé. Tests de mémoire ignorés."
        return
    fi
    
    print_header "Tests de fuites mémoire avancés"
    
    # Test mémoire avec une carte valide mais complexe
    print_test "Carte valide complexe - test de mémoire"
    complex_map="1111111111111111111111111\n"
    complex_map+="1P000000000000000000000C1\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1C1010101010101010101C101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1C1010101010101010101C101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1C1010101010101010101C101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1C1010101010101010101C101\n"
    complex_map+="1010101010101010101010101\n"
    complex_map+="1000000000000000000000001\n"
    complex_map+="1111111111111E11111111111\n"
    temp_file=$(create_map "complex_valid.ber" "$complex_map")
    
    output=$(valgrind --leak-check=full --error-exitcode=1 ./so_long "$temp_file" 2>&1)
    valgrind_status=$?
    
    if [ $valgrind_status -eq 0 ]; then
        print_success "Pas de fuites mémoire détectées sur une carte complexe valide."
    else
        print_failure "Valgrind a détecté des fuites mémoire sur une carte complexe valide."
        echo "$output" | grep -A 5 "LEAK SUMMARY"
    fi
    
    # Test mémoire avec une carte invalide - non rectangulaire
    print_test "Carte non rectangulaire - test de mémoire"
    temp_file=$(create_map "non_rect_mem.ber" "1111\n1PE1\n1C0\n1111")
    
    output=$(valgrind --leak-check=full --error-exitcode=1 ./so_long "$temp_file" 2>&1)
    valgrind_status=$?
    
    if echo "$output" | grep -q "Error" && [ $valgrind_status -eq 0 ]; then
        print_success "Pas de fuites mémoire détectées lors du rejet d'une carte non rectangulaire."
    else
        print_failure "Fuites mémoire détectées lors du rejet d'une carte non rectangulaire."
        echo "$output" | grep -A 5 "LEAK SUMMARY"
    fi
    
    # Test mémoire avec une carte invalide - caractères invalides
    print_test "Carte avec caractères invalides - test de mémoire"
    temp_file=$(create_map "invalid_chars_mem.ber" "1111\n1PE1\n1X01\n1111")
    
    output=$(valgrind --leak-check=full --error-exitcode=1 ./so_long "$temp_file" 2>&1)
    valgrind_status=$?
    
    if echo "$output" | grep -q "Error" && [ $valgrind_status -eq 0 ]; then
        print_success "Pas de fuites mémoire détectées lors du rejet d'une carte avec caractères invalides."
    else
        print_failure "Fuites mémoire détectées lors du rejet d'une carte avec caractères invalides."
        echo "$output" | grep -A 5 "LEAK SUMMARY"
    fi
    
    # Test mémoire avec plusieurs sorties (cas spécifique précédemment problématique)
    print_test "Carte avec plusieurs sorties - test de mémoire"
    temp_file=$(create_map "multiple_exits_mem.ber" "1111\n1PE1\n1E01\n1111")
    
    output=$(valgrind --leak-check=full --error-exitcode=1 ./so_long "$temp_file" 2>&1)
    valgrind_status=$?
    
    if echo "$output" | grep -q "Error" && [ $valgrind_status -eq 0 ]; then
        print_success "Pas de fuites mémoire détectées lors du rejet d'une carte avec plusieurs sorties."
    else
        print_failure "Fuites mémoire détectées lors du rejet d'une carte avec plusieurs sorties."
        echo "$output" | grep -A 5 "LEAK SUMMARY"
    fi
    
    # Test mémoire avec chemin inaccessible
    print_test "Carte avec chemin inaccessible - test de mémoire"
    temp_file=$(create_map "unreachable_path_mem.ber" "11111\n1P0E1\n11111\n10C01\n11111")
    
    output=$(valgrind --leak-check=full --error-exitcode=1 ./so_long "$temp_file" 2>&1)
    valgrind_status=$?
    
    if echo "$output" | grep -q "Error" && [ $valgrind_status -eq 0 ]; then
        print_success "Pas de fuites mémoire détectées lors du rejet d'une carte avec chemin inaccessible."
    else
        print_failure "Fuites mémoire détectées lors du rejet d'une carte avec chemin inaccessible."
        echo "$output" | grep -A 5 "LEAK SUMMARY"
    fi
}

# ----------------------------------------------
# Tests de cas limites
# ----------------------------------------------

test_edge_cases() {
    print_header "Tests de cas limites"
    
    # Test avec une carte minimale valide (3x3)
    print_test "Carte minimale valide (3x3)"
    temp_file=$(create_map "minimal.ber" "111\n1PE\n1C1")
    output=$(./so_long "$temp_file" 2>&1)
    if ! echo "$output" | grep -q "Error"; then
        print_success "Le programme accepte une carte minimale valide."
    else
        print_failure "Le programme rejette une carte minimale valide."
        print_info "Sortie: $output"
    fi
    
    # Test avec une carte avec beaucoup de collectibles
    print_test "Carte avec beaucoup de collectibles"
    many_collectibles="11111\n1P0E1\n1"
    for i in {1..100}; do
        many_collectibles+="C"
    done
    many_collectibles+="1\n11111"
    
    temp_file=$(create_map "many_collectibles.ber" "$many_collectibles")
    output=$(./so_long "$temp_file" 2>&1)
    if ! echo "$output" | grep -q "Error"; then
        print_success "Le programme accepte une carte avec beaucoup de collectibles."
    else
        print_failure "Le programme rejette une carte avec beaucoup de collectibles."
        print_info "Sortie: $output"
    fi
    
    # Test avec des caractères Unicode dans la carte
    print_test "Carte avec caractères Unicode"
    temp_file=$(create_map "unicode.ber" "1111\n1P€1\n1C01\n1111")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme détecte correctement les caractères Unicode invalides."
    else
        print_failure "Le programme devrait rejeter les cartes avec des caractères Unicode."
        print_info "Sortie: $output"
    fi
    
    # Test avec un fichier binaire
    print_test "Fichier binaire"
    dd if=/dev/urandom of="$TEMP_DIR/binary.ber" bs=1k count=1 2>/dev/null
    output=$(./so_long "$TEMP_DIR/binary.ber" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme gère correctement les fichiers binaires."
    else
        print_failure "Le programme devrait rejeter les fichiers binaires."
        print_info "Sortie: $output"
    fi
    
    # Test avec un fichier contenant seulement des retours à la ligne
    print_test "Fichier avec seulement des retours à la ligne"
    temp_file=$(create_map "newlines.ber" "\n\n\n\n\n")
    output=$(./so_long "$temp_file" 2>&1)
    if echo "$output" | grep -q "Error"; then
        print_success "Le programme gère correctement les fichiers avec seulement des retours à la ligne."
    else
        print_failure "Le programme devrait rejeter les fichiers avec seulement des retours à la ligne."
        print_info "Sortie: $output"
    fi
    
    # Test avec un fichier contenant une ligne très longue
    print_test "Fichier avec une ligne très longue"
    long_line=$(printf '1%.0s' {1..10000})
    temp_file=$(create_map "long_line.ber" "$long_line")
    output=$(timeout 5s ./so_long "$temp_file" 2>&1)
    timeout_status=$?
    
    if [ $timeout_status -eq 124 ]; then
        print_failure "Le programme a pris trop de temps pour traiter un fichier avec une ligne très longue."
    elif echo "$output" | grep -q "Error"; then
        print_success "Le programme gère correctement les fichiers avec des lignes très longues."
    else
        print_failure "Le programme devrait rejeter les fichiers avec des lignes très longues."
        print_info "Sortie: $output"
    fi
}

# ----------------------------------------------
# Programme principal
# ----------------------------------------------

# Nettoyer les fichiers temporaires en cas d'interruption
trap cleanup EXIT

# Exécuter les tests
check_prerequisites
test_arguments
test_map_validation
test_memory_leaks
test_edge_cases

# Afficher le résumé des tests
print_summary

# Nettoyage
cleanup

exit $FAILED_TESTS