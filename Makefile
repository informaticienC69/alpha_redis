# ==============================================================================
# Makefile - a-Redis : Moteur de stockage NoSQL In-Memory
# École Supérieure Polytechnique de Dakar - DIC1 - Module ASD
# ==============================================================================

# --- Compilateur et flags ---
CC      = gcc
CFLAGS  = -Wall -Wextra -Wpedantic -std=c11 -g -fsanitize=address
LDFLAGS = -fsanitize=address

# --- Dossiers ---
SRC_DIR   = src
INC_DIR   = include
TEST_DIR  = tests
BUILD_DIR = build

# --- Sources principales ---
SRCS = $(wildcard $(SRC_DIR)/core/*.c) \
       $(wildcard $(SRC_DIR)/cli/*.c)

# --- Sources de tests ---
TEST_SRCS = $(wildcard $(TEST_DIR)/core/*.c) \
            $(wildcard $(TEST_DIR)/cli/*.c)

# --- Objets ---
OBJS      = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
TEST_OBJS = $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/test_%.o, $(TEST_SRCS))

# --- Binaires ---
TARGET      = $(BUILD_DIR)/alpha-redis
TEST_TARGET = $(BUILD_DIR)/run_tests

# ==============================================================================
# Cibles principales
# ==============================================================================

.PHONY: all clean test valgrind help dirs

## Cible par défaut : compiler le binaire principal
all: dirs $(TARGET)

## Compiler le binaire principal
$(TARGET): $(OBJS) $(BUILD_DIR)/main.o
	$(CC) $(LDFLAGS) -o $@ $^
	@echo "\n[OK] Binaire compilé : $@"

## Règle générique : compiler chaque .c en .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

$(BUILD_DIR)/main.o: main.c
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

## Compiler et lancer les tests
test: dirs $(TEST_TARGET)
	@echo "\n[TEST] Exécution des tests..."
	./$(TEST_TARGET)

$(TEST_TARGET): $(OBJS) $(TEST_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILD_DIR)/test_%.o: $(TEST_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

## Créer les dossiers build si absents
dirs:
	@mkdir -p $(BUILD_DIR)/core $(BUILD_DIR)/cli \
	           $(BUILD_DIR)/test_core $(BUILD_DIR)/test_cli

## Lancer Valgrind sur le binaire principal
valgrind: all
	@echo "\n[VALGRIND] Analyse des fuites mémoire..."
	valgrind --leak-check=full \
	         --show-leak-kinds=all \
	         --track-origins=yes \
	         --verbose \
	         --error-exitcode=1 \
	         ./$(TARGET)

## Lancer Valgrind sur les tests
valgrind-test: test
	@echo "\n[VALGRIND] Analyse des fuites mémoire sur les tests..."
	valgrind --leak-check=full \
	         --show-leak-kinds=all \
	         --track-origins=yes \
	         --verbose \
	         --error-exitcode=1 \
	         ./$(TEST_TARGET)

## Nettoyer les fichiers compilés
clean:
	@rm -rf $(BUILD_DIR)
	@echo "[CLEAN] Dossier build supprimé."

## Afficher l'aide
help:
	@echo "========================================"
	@echo "  a-Redis - Commandes disponibles"
	@echo "========================================"
	@echo "  make          : Compiler le projet"
	@echo "  make test     : Compiler et lancer les tests"
	@echo "  make valgrind : Vérifier les fuites mémoire"
	@echo "  make valgrind-test : Valgrind sur les tests"
	@echo "  make clean    : Supprimer les fichiers build"
	@echo "  make help     : Afficher cette aide"
	@echo "========================================"
