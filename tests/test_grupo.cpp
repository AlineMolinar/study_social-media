#include "../third_party/doctest.h"

#include "../include/Grupo.hpp"

/// \test Testa o construtor válido de Grupo.
TEST_CASE("Construtor válido de Grupo") {
    Grupo g("Dev Team", "Grupo de desenvolvimento");

    CHECK(g.getId() > 0);
    CHECK(g.getNome() == "Dev Team");
    CHECK(g.getDescricao() == "Grupo de desenvolvimento");
    CHECK(g.getMembros().empty());
    CHECK(g.getTarefas().empty());
}

/// \test Testa se o construtor lança exceção para nome vazio.
TEST_CASE("Construtor inválido - nome vazio") {
    CHECK_THROWS_AS(Grupo("", "desc"), std::invalid_argument);
}

/// \test Testa se o construtor lança exceção para descrição vazia.
TEST_CASE("Construtor inválido - descricao vazia") {
    CHECK_THROWS_AS(Grupo("Nome", ""), std::invalid_argument);
}

/// \test Testa a adição de um membro válido a um grupo.
TEST_CASE("Adicionar membro") {
    Grupo g("G1", "D1");

    g.adicionarMembro(10);

    auto membros = g.getMembros();

    REQUIRE(membros.size() == 1);
    CHECK(membros[0] == 10);
}

/// \test Testa se adicionar um membro com ID inválido lança exceção.
TEST_CASE("Adicionar membro inválido - id <= 0") {
    Grupo g("G1", "D1");

    CHECK_THROWS_AS(g.adicionarMembro(0), std::invalid_argument);
    CHECK_THROWS_AS(g.adicionarMembro(-5), std::invalid_argument);
}

/// \test Testa se impedir membros duplicados funciona corretamente.
TEST_CASE("Adicionar membro duplicado") {
    Grupo g("G1", "D1");

    g.adicionarMembro(5);
    CHECK_THROWS_AS(g.adicionarMembro(5), std::logic_error);
}

/// \test Testa a remoção de um membro existente.
TEST_CASE("Remover membro") {
    Grupo g("G1", "D1");

    g.adicionarMembro(1);
    g.adicionarMembro(2);

    g.removerMembro(1);

    auto membros = g.getMembros();
    CHECK(membros.size() == 1);
    CHECK(membros[0] == 2);
}

/// \test Testa se remover membro inexistente gera exceção.
TEST_CASE("Remover membro inexistente") {
    Grupo g("G1", "D1");

    g.adicionarMembro(1);
    CHECK_THROWS_AS(g.removerMembro(2), std::logic_error);
}

/// \test Testa a busca por um membro dentro do grupo.
TEST_CASE("Buscar membro") {
    Grupo g("G1", "D1");

    g.adicionarMembro(3);

    CHECK(g.buscarMembro(3) == true);
    CHECK(g.buscarMembro(2) == false);
}

/// \test Testa a edição de um membro existente.
TEST_CASE("Editar membro") {
    Grupo g("G1", "D1");

    g.adicionarMembro(10);
    g.editarMembro(10, 20);

    auto membros = g.getMembros();
    CHECK(membros.size() == 1);
    CHECK(membros[0] == 20);
}

/// \test Testa adicionar uma tarefa válida ao grupo.
TEST_CASE("Adicionar tarefa") {
    Grupo g("G1", "D1");

    g.adicionarTarefa(7);

    auto tarefas = g.getTarefas();
    CHECK(tarefas.size() == 1);
    CHECK(tarefas[0] == 7);
}

/// \test Testa se adicionar tarefa inválida gera erro.
TEST_CASE("Adicionar tarefa inválida") {
    Grupo g("G1", "D1");

    CHECK_THROWS_AS(g.adicionarTarefa(0), std::invalid_argument);
}

/// \test Testa impedir tarefas duplicadas.
TEST_CASE("Adicionar tarefa duplicada") {
    Grupo g("G1", "D1");

    g.adicionarTarefa(10);
    CHECK_THROWS_AS(g.adicionarTarefa(10), std::logic_error);
}

/// \test Testa remoção de uma tarefa existente.
TEST_CASE("Remover tarefa") {
    Grupo g("G1", "D1");

    g.adicionarTarefa(5);
    g.adicionarTarefa(9);

    g.removerTarefa(5);

    auto tarefas = g.getTarefas();
    CHECK(tarefas.size() == 1);
    CHECK(tarefas[0] == 9);
}

/// \test Testa a busca de uma tarefa no grupo.
TEST_CASE("Buscar tarefa") {
    Grupo g("G1", "D1");

    g.adicionarTarefa(42);

    CHECK(g.buscarTarefa(42) == true);
    CHECK(g.buscarTarefa(99) == false);
}

/// \test Testa a edição de uma tarefa do grupo.
TEST_CASE("Editar tarefa") {
    Grupo g("G1", "D1");

    g.adicionarTarefa(2);
    g.editarTarefa(2, 8);

    auto tarefas = g.getTarefas();
    CHECK(tarefas.size() == 1);
    CHECK(tarefas[0] == 8);
}

/// \test Testa serialização e desserialização JSON da classe Grupo.
TEST_CASE("Teste JSON - toJson e fromJson") {
    Grupo g("Equipe X", "Descricao X");
    g.adicionarMembro(3);
    g.adicionarTarefa(7);

    json j = g.toJson();

    CHECK(j["id_grupo"].is_number());
    CHECK(j["nome"] == "Equipe X");
    CHECK(j["membros"].get<std::vector<int>>() == std::vector<int>{3});
    CHECK(j["tarefas"].get<std::vector<int>>() == std::vector<int>{7});

    // Restaurar
    Grupo g2;
    g2.fromJson(j);

    CHECK(g2.getId() == j["id_grupo"].get<int>());
    CHECK(g2.getNome() == "Equipe X");
    CHECK(g2.getMembros() == std::vector<int>{3});
    CHECK(g2.getTarefas() == std::vector<int>{7});
}
