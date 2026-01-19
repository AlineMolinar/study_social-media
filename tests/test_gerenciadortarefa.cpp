#include "../third_party/doctest.h"
#include "../include/GerenciarTarefa.hpp"
#include "../include/Tarefa.hpp"
#include "../include/Comentario.hpp"

#include <ctime>
#include <cstdio>
#include <fstream>

/**
 * @file test_gerenciar_tarefas.cpp
 * @brief Testes unitários da classe GerenciarTarefas usando Doctest.
 */

/**
 * @brief Testa a adição de uma tarefa válida.
 */
TEST_CASE("Adicionar tarefa válida") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    g.adicionarTarefa("T1", "Descricao1", "Pendente", futuro, 1);

    auto tarefas = g.getTarefas();
    REQUIRE(tarefas.size() == 1);
    CHECK(tarefas[0].getTitulo() == "T1");
}

/**
 * @brief Testa a adição de uma tarefa com título duplicado.
 */
TEST_CASE("Adicionar tarefa inválida - título duplicado") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    g.adicionarTarefa("Repetida", "D", "Pendente", futuro, 1);
    CHECK_THROWS_AS(
        g.adicionarTarefa("Repetida", "Outra", "Pendente", futuro, 1),
        TarefaException
    );
}

/**
 * @brief Testa a adição de tarefas com campos vazios.
 */
TEST_CASE("Adicionar tarefa inválida - campos vazios") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    CHECK_THROWS_AS(g.adicionarTarefa("", "D", "Pendente", futuro, 1), std::invalid_argument);
    CHECK_THROWS_AS(g.adicionarTarefa("A", "", "Pendente", futuro, 1), std::invalid_argument);
    CHECK_THROWS_AS(g.adicionarTarefa("A", "D", "", futuro, 1), std::invalid_argument);
}

/**
 * @brief Testa a adição de tarefa com data de entrega no passado.
 */
TEST_CASE("Adicionar tarefa - data no passado") {
    GerenciarTarefas g;
    std::time_t passado = std::time(nullptr) - 1000;

    CHECK_THROWS_AS(
        g.adicionarTarefa("A", "B", "Pend", passado, 1),
        std::invalid_argument
    );
}

/**
 * @brief Testa a edição de uma tarefa existente com sucesso.
 */
TEST_CASE("Editar tarefa - sucesso") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;
    g.adicionarTarefa("Original", "Desc", "Pendente", futuro, 1);

    int id = g.buscarIdTarefaPorTitulo("Original");
    std::time_t novo_futuro = std::time(nullptr) + 20000;

    bool ok = g.editarTarefa(id, "NovoTitulo", "NovaDesc", "Concluída", novo_futuro);
    CHECK(ok == true);

    Tarefa* t = g.buscarTarefa(id);
    REQUIRE(t != nullptr);
    CHECK(t->getTitulo() == "NovoTitulo");
    CHECK(t->getDescricao() == "NovaDesc");
    CHECK(t->getStatus() == "Concluída");
}

/**
 * @brief Testa a edição de uma tarefa com ID inexistente.
 */
TEST_CASE("Editar tarefa - id inexistente") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    CHECK_THROWS_AS(
        g.editarTarefa(999, "A", "B", "P", futuro),
        TarefaException
    );
}

/**
 * @brief Testa a edição de uma tarefa para um título duplicado.
 */
TEST_CASE("Editar tarefa - título duplicado") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    g.adicionarTarefa("T1", "D1", "Pendente", futuro, 1);
    g.adicionarTarefa("T2", "D2", "Pendente", futuro, 1);

    int id = g.buscarIdTarefaPorTitulo("T1");

    CHECK_THROWS_AS(
        g.editarTarefa(id, "T2", "Outra", "Pendente", futuro),
        TarefaException
    );
}

/**
 * @brief Testa a exclusão de uma tarefa existente.
 */
TEST_CASE("Excluir tarefa - sucesso") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    g.adicionarTarefa("T1", "D1", "Pendente", futuro, 1);

    int id = g.buscarIdTarefaPorTitulo("T1");
    bool ok = g.excluirTarefa(id);

    CHECK(ok == true);
    CHECK(g.buscarTarefa(id) == nullptr);
}

/**
 * @brief Testa a exclusão de uma tarefa com ID inválido.
 */
TEST_CASE("Excluir tarefa - id inválido") {
    GerenciarTarefas g;

    CHECK_THROWS_AS(
        g.excluirTarefa(999),
        TarefaException
    );
}

/**
 * @brief Testa a busca de uma tarefa por título.
 */
TEST_CASE("Buscar tarefa por título") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;

    g.adicionarTarefa("TituloA", "D", "P", futuro, 1);

    CHECK(g.buscarIdTarefaPorTitulo("TituloA") > 0);
    CHECK_THROWS_AS(
        g.buscarIdTarefaPorTitulo("Inexistente"),
        TarefaException
    );
}

/**
 * @brief Testa a adição de um comentário válido à tarefa.
 */
TEST_CASE("Adicionar comentário") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;
    g.adicionarTarefa("Comentável", "D", "Pendente", futuro, 1);

    int id = g.buscarIdTarefaPorTitulo("Comentável");

    bool ok = g.adicionarComentario(5, "Olá mundo", id);
    CHECK(ok == true);

    Tarefa* t = g.buscarTarefa(id);
    auto comentarios = t->getComentarios();

    REQUIRE(comentarios.size() == 1);
    CHECK(comentarios[0].getTexto() == "Olá mundo");
    CHECK(comentarios[0].getIdAutor() == 5);
}

/**
 * @brief Testa a adição de comentários inválidos (IDs ou texto inválidos).
 */
TEST_CASE("Adicionar comentário inválido") {
    GerenciarTarefas g;
    std::time_t futuro = std::time(nullptr) + 10000;
    g.adicionarTarefa("Teste", "D", "Pendente", futuro, 1);

    int id = g.buscarIdTarefaPorTitulo("Teste");

    CHECK_THROWS_AS(g.adicionarComentario(0, "a", id), std::invalid_argument);
    CHECK_THROWS_AS(g.adicionarComentario(-3, "a", id), std::invalid_argument);
    CHECK_THROWS_AS(g.adicionarComentario(2, "", id), std::invalid_argument);
    CHECK_THROWS_AS(g.adicionarComentario(2, "ok", 999), std::invalid_argument);
}
