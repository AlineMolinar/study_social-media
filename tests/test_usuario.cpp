/**
 * @file tests_usuario.cpp
 * @brief Testes unitários da classe Usuario utilizando o framework doctest.
 *
 * Este arquivo contém testes relacionados aos construtores, setters,
 * validação de dados e serialização/deserialização JSON da classe Usuario.
 */

#include "../third_party/doctest.h"
#include "../include/Usuario.hpp"

/**
 * @test Verifica se o construtor padrão inicializa os atributos corretamente.
 *
 * Deve garantir que:
 * - ID seja 0;
 * - nome e e-mail sejam strings vazias.
 */
TEST_CASE("Construtor padrao inicializa corretamente") {
    Usuario u;

    CHECK(u.getId() == 0);
    CHECK(u.getNome() == "");
    CHECK(u.getEmail() == "");
}

/**
 * @test Testa o construtor parametrizado para criação válida de usuário.
 *
 * Verifica se:
 * - os valores são atribuídos corretamente;
 * - o ID gerado é maior que zero.
 */
TEST_CASE("Construtor parametrizado cria usuario valido") {
    Usuario u("Alice", "alice@example.com");

    CHECK(u.getNome() == "Alice");
    CHECK(u.getEmail() == "alice@example.com");
    CHECK(u.getId() > 0);
}

/**
 * @test Verifica se o construtor lança exceção ao receber nome vazio.
 */
TEST_CASE("Construtor deve falhar com nome vazio") {
    CHECK_THROWS_AS(Usuario("", "a@b.com"), std::invalid_argument);
}

/**
 * @test Verifica se o construtor lança exceção ao receber e-mail vazio.
 */
TEST_CASE("Construtor deve falhar com email vazio") {
    CHECK_THROWS_AS(Usuario("Alice", ""), std::invalid_argument);
}

/**
 * @test Verifica se o construtor lança exceção ao receber e-mail inválido (sem '@').
 */
TEST_CASE("Construtor deve falhar com email sem @") {
    CHECK_THROWS_AS(Usuario("Alice", "emailinvalido.com"), std::invalid_argument);
}

/**
 * @test Testa o método setNome, incluindo validação de entrada.
 *
 * Verifica:
 * - alteração correta do nome;
 * - lançamento de exceção quando o nome é vazio.
 */
TEST_CASE("setNome funciona e valida corretamente") {
    Usuario u("Alice", "a@b.com");
    u.setNome("Carla");

    CHECK(u.getNome() == "Carla");
    CHECK_THROWS_AS(u.setNome(""), std::invalid_argument);
}

/**
 * @test Testa o método setEmail, incluindo validação de entrada.
 *
 * Verifica:
 * - alteração correta do e-mail;
 * - exceções para e-mail vazio ou sem '@'.
 */
TEST_CASE("setEmail funciona e valida corretamente") {
    Usuario u("Alice", "a@b.com");
    u.setEmail("novo@dominio.com");

    CHECK(u.getEmail() == "novo@dominio.com");
    CHECK_THROWS_AS(u.setEmail(""), std::invalid_argument);
    CHECK_THROWS_AS(u.setEmail("aaa.com"), std::invalid_argument);
}

/**
 * @test Testa se o método toJson gera uma estrutura JSON correta.
 *
 * Verifica se os campos "nome", "email" e "id" são preservados corretamente.
 */
TEST_CASE("toJson gera JSON correto") {
    Usuario u("Alice", "alice@test.com");
    auto j = u.toJson();

    CHECK(j["nome"] == "Alice");
    CHECK(j["email"] == "alice@test.com");
    CHECK(j["id"] == u.getId());
}

/**
 * @test Testa se o método fromJson carrega corretamente os dados do usuário.
 *
 * Verifica:
 * - atribuição dos campos "id", "nome" e "email".
 */
TEST_CASE("fromJson carrega usuario corretamente") {
    json j;
    j["id"] = 42;
    j["nome"] = "Pedro";
    j["email"] = "pedro@test.com";

    Usuario u;
    u.fromJson(j);

    CHECK(u.getId() == 42);
    CHECK(u.getNome() == "Pedro");
    CHECK(u.getEmail() == "pedro@test.com");
}