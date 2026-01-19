#include "../third_party/doctest.h"
#include "../include/Tarefa.hpp"
#include "../include/Comentario.hpp"
#include <ctime>

/**
 * @file test_tarefa.cpp
 * @brief Testes unitários da classe Tarefa usando Doctest.
 */

/**
 * @brief Testa o construtor padrão da classe Tarefa.
 */
TEST_CASE("Tarefa: construtor padrão") {
    Tarefa t;

    CHECK(t.getTitulo() == "");
    CHECK(t.getDescricao() == "");
    CHECK(t.getStatus() == "");
    CHECK(t.getIdCriador() == 0);
    CHECK(t.getDataDeEntrega() == 0);
    CHECK(t.getComentarios().empty());
}

/**
 * @brief Testa o construtor completo com parâmetros válidos.
 */
TEST_CASE("Tarefa: construtor completo") {
    time_t futura = std::time(nullptr) + 86400;

    Tarefa t(
        "Estudar C++",
        "Implementar classes",
        "Em andamento",
        futura,
        10
    );

    CHECK(t.getTitulo() == "Estudar C++");
    CHECK(t.getDescricao() == "Implementar classes");
    CHECK(t.getStatus() == "Em andamento");
    CHECK(t.getIdCriador() == 10);
    CHECK(t.getDataDeEntrega() == futura);
}

/**
 * @brief Verifica se construtor lança exceção quando o título é vazio.
 */
TEST_CASE("Tarefa: titulo vazio lança exceção") {
    time_t futura = std::time(nullptr) + 1000;
    CHECK_THROWS_AS(Tarefa("", "Desc", "OK", futura, 1), std::invalid_argument);
}

/**
 * @brief Verifica se construtor lança exceção quando a descrição é vazia.
 */
TEST_CASE("Tarefa: descricao vazia lança exceção") {
    time_t futura = std::time(nullptr) + 1000;
    CHECK_THROWS_AS(Tarefa("Titulo", "", "OK", futura, 1), std::invalid_argument);
}

/**
 * @brief Verifica se construtor lança exceção quando o status é vazio.
 */
TEST_CASE("Tarefa: status vazio lança exceção") {
    time_t futura = std::time(nullptr) + 1000;
    CHECK_THROWS_AS(Tarefa("Titulo", "Desc", "", futura, 1), std::invalid_argument);
}

/**
 * @brief Verifica se construtor aceita data de entrega passada.
 */
TEST_CASE("Tarefa: data de entrega passada lança exceção") {
    std::time_t agora = std::time(nullptr);
    std::time_t passada = agora - 1000;

    CHECK_THROWS_AS(Tarefa("Titulo", "Desc", "OK", passada, 1), std::invalid_argument);
}


/**
 * @brief Verifica se construtor lança exceção quando ID do criador é inválido.
 */
TEST_CASE("Tarefa: id criador inválido lança exceção") {
    time_t futura = std::time(nullptr) + 1000;
    CHECK_THROWS_AS(Tarefa("Titulo", "Desc", "OK", futura, 0), std::invalid_argument);
}

/**
 * @brief Testa getters e setters da classe Tarefa.
 */
TEST_CASE("Tarefa: getters e setters") {
    Tarefa t;
    time_t futura = std::time(nullptr) + 1000;

    t.setTitulo("Novo titulo");
    t.setDescricao("Nova descricao");
    t.setStatus("Concluída");
    t.setDataDeEntrega(futura);

    CHECK(t.getTitulo() == "Novo titulo");
    CHECK(t.getDescricao() == "Nova descricao");
    CHECK(t.getStatus() == "Concluída");
    CHECK(t.getDataDeEntrega() == futura);
}

/**
 * @brief Testa a adição de comentários à tarefa.
 */
TEST_CASE("Tarefa: adicionar comentários") {
    time_t futura = std::time(nullptr) + 1000;

    Tarefa t("Teste", "Desc", "OK", futura, 5);
    int idT = t.getId();

    t.adicionarComentario(101, "Primeiro comentário", idT);
    t.adicionarComentario(102, "Segundo comentário", idT);

    const auto& coms = t.getComentarios();

    REQUIRE(coms.size() == 2);

    CHECK(coms[0].getTexto() == "Primeiro comentário");
    CHECK(coms[0].getIdAutor() == 101);

    CHECK(coms[1].getTexto() == "Segundo comentário");
    CHECK(coms[1].getIdAutor() == 102);

    CHECK(coms[0].getIdTarefa() == idT);
    CHECK(coms[1].getIdTarefa() == idT);
}

/**
 * @brief Testa a serialização da tarefa para JSON.
 */
TEST_CASE("Tarefa: toJson retorna dados corretos") {
    time_t futura = std::time(nullptr) + 1000;

    Tarefa t("Titulo", "Desc", "OK", futura, 7);
    t.adicionarComentario(1, "Coment", t.getId());

    json j = t.toJson();

    CHECK(j["titulo"] == "Titulo");
    CHECK(j["descricao"] == "Desc");
    CHECK(j["status"] == "OK");
    CHECK(j["id_usuario_criador"] == 7);
    CHECK(j["comentarios"].size() == 1);
}
