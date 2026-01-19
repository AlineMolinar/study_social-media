#include "../third_party/doctest.h"

#include "../include/Comentario.hpp"

/**
 * @test Verifica se o construtor válido inicializa corretamente um Comentario.
 */
TEST_CASE("Comentario - construtor válido") {
    Comentario c(10, "Texto exemplo", 5);

    CHECK(c.getIdAutor() == 10);
    CHECK(c.getTexto() == "Texto exemplo");
    CHECK(c.getIdTarefa() == 5);
    CHECK(c.estaAtivo() == true);
}

/**
 * @test Garante que o ID do comentário é autoincrementado.
 */
TEST_CASE("Comentario - ID deve ser autoincrementado") {
    Comentario c1(1, "Primeiro", 1);
    Comentario c2(2, "Segundo", 2);

    CHECK(c2.getId() == c1.getId() + 1);
}

/**
 * @test Verifica se o construtor lança exceção ao receber idAutor inválido.
 */
TEST_CASE("Comentario - construtor deve lançar exceção para autor inválido") {
    CHECK_THROWS_AS(Comentario(-1, "teste", 2), std::invalid_argument);
    CHECK_THROWS_AS(Comentario(0, "teste", 2), std::invalid_argument);
}

/**
 * @test Verifica se o construtor lança exceção ao receber texto vazio.
 */
TEST_CASE("Comentario - construtor deve lançar exceção para texto vazio") {
    CHECK_THROWS_AS(Comentario(1, "", 2), std::invalid_argument);
    CHECK_THROWS_AS(Comentario(1, "     ", 2), std::invalid_argument);
}

/**
 * @test Verifica se o construtor lança exceção ao receber idTarefa inválido.
 */
TEST_CASE("Comentario - construtor deve lançar exceção para id_tarefa inválido") {
    CHECK_THROWS_AS(Comentario(1, "texto", 0), std::invalid_argument);
    CHECK_THROWS_AS(Comentario(1, "texto", -3), std::invalid_argument);
}

/**
 * @test Testa se setTexto atualiza corretamente o texto do comentário.
 */
TEST_CASE("Comentario - setTexto deve atualizar texto") {
    Comentario c(1, "Texto antigo", 4);

    c.setTexto("Novo texto");
    CHECK(c.getTexto() == "Novo texto");
}

/**
 * @test Garante que setTexto lança exceção ao receber texto vazio.
 */
TEST_CASE("Comentario - setTexto deve lançar exceção para texto vazio") {
    Comentario c(1, "texto", 10);

    CHECK_THROWS_AS(c.setTexto(""), std::invalid_argument);
}

/**
 * @test Verifica se editar funciona quando o comentário está ativo.
 */
TEST_CASE("Comentario - editar deve funcionar quando ativo") {
    Comentario c(1, "Texto original", 3);

    c.editar("Texto alterado");
    CHECK(c.getTexto() == "Texto alterado");
}

/**
 * @test Verifica se deletar marca o comentário como inativo.
 */
TEST_CASE("Comentario - deletar deve marcar comentário como inativo") {
    Comentario c(1, "Texto", 5);

    c.deletar();
    CHECK(c.estaAtivo() == false);
    CHECK(c.getTexto() == "[Comentário removido]");
}

/**
 * @test Garante que setTexto falha se o comentário estiver deletado.
 */
TEST_CASE("Comentario - setTexto deve falhar se comentário estiver deletado") {
    Comentario c(1, "Texto", 4);

    c.deletar();

    CHECK_THROWS_AS(c.setTexto("novo texto"), std::logic_error);
}

/**
 * @test Testa se toJson gera um JSON válido e coerente.
 */
TEST_CASE("Comentario - toJson deve gerar JSON válido") {
    Comentario c(10, "Teste JSON", 7);

    json j = c.toJson();

    CHECK(j["id"].is_number());
    CHECK(j["idAutor"] == 10);
    CHECK(j["texto"] == "Teste JSON");
    CHECK(j["idTarefa"] == 7);
    CHECK(j["ativo"] == true);
}

/**
 * @test Verifica se fromJson carrega corretamente os dados do JSON.
 */
TEST_CASE("Comentario - fromJson deve carregar corretamente") {
    json j;
    j["id"] = 50;
    j["idAutor"] = 3;
    j["texto"] = "Texto salvo";
    j["dataHora"] = std::time(nullptr);
    j["idTarefa"] = 9;
    j["ativo"] = true;

    Comentario c;
    c.fromJson(j);

    CHECK(c.getId() == 50);
    CHECK(c.getIdAutor() == 3);
    CHECK(c.getTexto() == "Texto salvo");
    CHECK(c.getIdTarefa() == 9);
    CHECK(c.estaAtivo() == true);
}
