#include "../third_party/doctest.h"

#include "../include/GerenciarGrupo.hpp"
#include "../include/Grupo.hpp"

/// \test Testa se o GerenciadorDeGrupo consegue adicionar grupos corretamente.
TEST_CASE("GerenciarGrupo - adicionar grupos") {
    GerenciadorDeGrupo ger;

    Grupo g1("Grupo A", "Descrição A");
    Grupo g2("Grupo B", "Descrição B");

    CHECK_NOTHROW(ger.adicionarGrupo(g1));
    CHECK_NOTHROW(ger.adicionarGrupo(g2));

    CHECK(ger.getGrupos().size() == 2);
}

/// \test Testa se o gerenciador impede a inserção de grupos com IDs repetidos.
TEST_CASE("GerenciarGrupo - não permitir grupos com IDs repetidos") {
    GerenciadorDeGrupo ger;

    Grupo g1("Grupo A", "Desc A");
    Grupo g2("Grupo B", "Desc B");

    g2.setId(g1.getId());  
    ger.adicionarGrupo(g1);
    CHECK_THROWS_AS(ger.adicionarGrupo(g2), std::logic_error);
}

/// \test Testa se o gerenciador impede a inserção de grupos com nomes repetidos.
TEST_CASE("GerenciarGrupo - não permitir grupos com nomes repetidos") {
    GerenciadorDeGrupo ger;

    Grupo g1("Grupo A", "Desc A");
    Grupo g2("Grupo A", "Desc B");

    ger.adicionarGrupo(g1);
    CHECK_THROWS_AS(ger.adicionarGrupo(g2), std::logic_error);
}

/// \test Testa se a remoção de grupos funciona corretamente e lança exceção quando necessário.
TEST_CASE("GerenciarGrupo - remover grupos") {
    GerenciadorDeGrupo ger;

    Grupo g1("Grupo A", "Desc A");
    Grupo g2("Grupo B", "Desc B");

    ger.adicionarGrupo(g1);
    ger.adicionarGrupo(g2);

    CHECK_NOTHROW(ger.removerGrupo(g1.getId()));
    CHECK(ger.getGrupos().size() == 1);

    CHECK_THROWS_AS(ger.removerGrupo(g1.getId()), std::logic_error);
}

/// \test Testa a busca de um grupo pelo seu ID.
TEST_CASE("GerenciarGrupo - buscarGrupo por ID") {
    GerenciadorDeGrupo ger;

    Grupo g1("X", "Texto");
    ger.adicionarGrupo(g1);

    Grupo* ptr = ger.buscarGrupo(g1.getId());
    CHECK(ptr != nullptr);
    CHECK(ptr->getNome() == "X");

    CHECK(ger.buscarGrupo(9999) == nullptr);
}

/// \test Testa a edição de um grupo existente.
TEST_CASE("GerenciarGrupo - editar grupo") {
    GerenciadorDeGrupo ger;

    Grupo g1("Antigo Nome", "Antiga Desc");
    ger.adicionarGrupo(g1);

    CHECK_NOTHROW(
        ger.editarGrupo(g1.getId(), "Novo Nome", "Nova Desc")
    );

    Grupo* editado = ger.buscarGrupo(g1.getId());
    REQUIRE(editado != nullptr);

    CHECK(editado->getNome() == "Novo Nome");
    CHECK(editado->getDescricao() == "Nova Desc");
}

/// \test Testa se a edição falha quando o novo nome é vazio.
TEST_CASE("GerenciarGrupo - editar grupo com nome vazio deve lançar exceção") {
    GerenciadorDeGrupo ger;

    Grupo g1("Teste", "Desc");
    ger.adicionarGrupo(g1);

    CHECK_THROWS_AS(
        ger.editarGrupo(g1.getId(), "", "Nova"),
        std::invalid_argument
    );
}

/// \test Testa a busca do ID de um grupo pelo seu nome.
TEST_CASE("GerenciarGrupo - buscar ID por nome") {
    GerenciadorDeGrupo ger;

    Grupo g1("AAA", "desc");
    ger.adicionarGrupo(g1);

    CHECK(ger.buscarIdGrupoPorNome("AAA") == g1.getId());
    CHECK(ger.buscarIdGrupoPorNome("Inexistente") == -1);
}
