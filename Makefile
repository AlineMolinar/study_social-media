CC = g++
CFLAGS = -std=c++11 -Wall --coverage
LDFLAGS = --coverage

TARGET = program
TARGET_TESTS = program_tests

SAVE_DIR     = ./json
BUILD_DIR    = ./build
SRC_DIR      = ./src
INCLUDE_DIR  = ./include
TEST_DIR     = ./tests
COVERAGE_DIR = ./coverage
THIRD_DIR    = ./third_party

ifdef OS
   RM = del /Q /F
   FixPath = $(subst /,\,$1)
   EXEC = program.exe
else
   RM = rm -f
   FixPath = $1
   EXEC = program
endif

# =====================================================================
#                    DEFINIÇÃO DE OBJETOS
# =====================================================================

# Objetos que fazem parte da lógica do sistema (sem a main.cpp)
SRC_OBJECTS := \
    $(BUILD_DIR)/Usuario.o \
    $(BUILD_DIR)/GerenciarUsuario.o \
    $(BUILD_DIR)/Tarefa.o \
    $(BUILD_DIR)/GerenciarTarefa.o \
    $(BUILD_DIR)/Comentario.o \
    $(BUILD_DIR)/Grupo.o \
    $(BUILD_DIR)/GerenciarGrupo.o \
    $(BUILD_DIR)/Notificacao.o \
    $(BUILD_DIR)/Sistema.o

# Cria uma lista paralela de objetos para os testes (troca .o por .t.o)
# Ex: build/Sistema.o vira build/Sistema.t.o
SRC_TEST_OBJECTS := $(SRC_OBJECTS:%.o=%.t.o)

# =====================================================================
#                    GARANTE QUE A PASTA BUILD EXISTE
# =====================================================================

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# =====================================================================
#                    COMPILAÇÃO PRINCIPAL (APP)
# =====================================================================

all: $(BUILD_DIR)/$(TARGET)

# O programa principal precisa de todos os objetos + main.o
$(BUILD_DIR)/$(TARGET): $(SRC_OBJECTS) $(BUILD_DIR)/main.o
	$(CC) $(CFLAGS) -o $@ $^

# Regra padrão para .o (COMPILAÇÃO NORMAL: TESTING NÃO É DEFINIDO ou é 0)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I $(INCLUDE_DIR) -c $< -o $@

# =====================================================================
#                    COMPILAÇÃO DOS TESTES
# =====================================================================

# Regra especial para .t.o (COMPILAÇÃO DE TESTE: TESTING = 1)
$(BUILD_DIR)/%.t.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DTESTING=1 -I $(INCLUDE_DIR) -c $< -o $@

# Regra para compilar os arquivos da pasta tests/
$(BUILD_DIR)/%.test.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I $(INCLUDE_DIR) -I $(THIRD_DIR) -c $< -o $@

TEST_SOURCES := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJECTS := $(TEST_SOURCES:$(TEST_DIR)/%.cpp=$(BUILD_DIR)/%.test.o)

# Linkagem dos testes usando os objetos .t.o (com flag ativada)
tests: $(SRC_TEST_OBJECTS) $(TEST_OBJECTS)
	$(CC) $(CFLAGS) -o $(TEST_DIR)/$(TARGET_TESTS) \
		$(SRC_TEST_OBJECTS) $(TEST_OBJECTS)

run_tests: tests
	./tests/$(TARGET_TESTS)

# =====================================================================
#                    EXECUÇÃO
# =====================================================================

.PHONY: run
run: all
	./$(BUILD_DIR)/$(TARGET)

# =====================================================================
#                    COVERAGE
# =====================================================================

coverage: run_tests
	gcovr -r . --exclude="third_party/doctest.h"

coverage_html: run_tests
	gcovr -r . --exclude="third_party/doctest.h" \
		--html --html-details \
		-o $(COVERAGE_DIR)/relatorio.html

# =====================================================================
#                    DOCUMENTAÇÃO
# =====================================================================

documentation:
	doxygen Doxyfile

# =====================================================================
#                    CLEAN
# =====================================================================

clean:
	$(RM) $(call FixPath,$(SAVE_DIR)/*.json)
	$(RM) $(call FixPath,$(BUILD_DIR)/*.o)
	$(RM) $(call FixPath,$(BUILD_DIR)/*.t.o)
	$(RM) $(call FixPath,$(BUILD_DIR)/*.gcda)
	$(RM) $(call FixPath,$(BUILD_DIR)/*.gcno)
	$(RM) $(call FixPath,$(BUILD_DIR)/$(TARGET))
	$(RM) $(call FixPath,./*.gcda)
	$(RM) $(call FixPath,./*.gcno)
	$(RM) $(call FixPath,$(COVERAGE_DIR)/*)