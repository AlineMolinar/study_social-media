/**
 * @file tests.cpp
 * @brief Conjunto de testes unitários utilizando o framework doctest.
 *
 * Este arquivo contém testes para as classes GerenciarUsuarios, Usuario,
 * Tarefa, Grupo e GerenciarTarefas, verificando operações como criação,
 * busca, edição, remoção e associação entre entidades.
 */

#include "../third_party/doctest.h"
#define TESTING 1

#include "../include/GerenciarUsuario.hpp"
#include "../include/Tarefa.hpp"
#include "../include/Grupo.hpp"
#include "../include/GerenciarTarefa.hpp"

/**
 * @brief Testa a criação de usuários no GerenciarUsuarios.
 *
 * Verifica:
 * - criação válida de um usuário;
 * - detecção de e-mail duplicado;
 * - detecção de nome duplicado.
 */
TEST_CASE("Criar usuario") {
    GerenciarUsuarios gu;

    Usuario* u1 = gu.criarUsuario("Alice", "alice@email");
    REQUIRE(u1 != nullptr);
    CHECK(u1->getNome() == "Alice");
    CHECK(u1->getEmail() == "alice@email");

    CHECK_THROWS_AS(gu.criarUsuario("Outro", "alice@email"), UsuarioException);
    CHECK_THROWS_AS(gu.criarUsuario("Alice", "outro@email"), UsuarioException);
}

/**
 * @brief Testa a listagem de usuários cadastrados.
 *
 * Verifica se o método retorna a quantidade correta de usuários.
 */
TEST_CASE("Listar usuarios") {
    GerenciarUsuarios gu;

    gu.criarUsuario("A", "a@x");
    gu.criarUsuario("B", "b@x");

    auto lista = gu.listarUsuarios();
    CHECK(lista.size() == 2);
}

/**
 * @brief Testa a busca de usuário pelo seu ID.
 *
 * Verifica:
 * - retorno correto quando o ID existe;
 * - lançamento de exceção quando o ID não existe.
 */
TEST_CASE("Buscar por ID") {
    GerenciarUsuarios gu;

    Usuario* u = gu.criarUsuario("Carlos", "c@x");
    int id = u->getId();

    CHECK(gu.buscarUsuarioPorId(id)->getNome() == "Carlos");
    CHECK_THROWS_AS(gu.buscarUsuarioPorId(999), UsuarioException);
}

/**
 * @brief Testa a busca do ID de um usuário a partir de seu nome.
 *
 * Verifica:
 * - retorno correto do ID quando o nome existe;
 * - retorno -1 quando não existe.
 */
TEST_CASE("Buscar ID por nome") {
    GerenciarUsuarios gu;

    auto* u = gu.criarUsuario("Daniel", "d@x");
    CHECK(gu.buscarIdPorNome("Daniel") == u->getId());
    CHECK(gu.buscarIdPorNome("NaoExiste") == -1);
}

/**
 * @brief Testa a busca de usuários por nome parcial.
 *
 * Verifica:
 * - retorno correto de usuários com o mesmo prefixo;
 * - lançamento de exceção quando nenhum usuário corresponde.
 */
TEST_CASE("Buscar usuarios por nome (parcial)") {
    GerenciarUsuarios gu;

    gu.criarUsuario("Carla", "c1@x");
    gu.criarUsuario("Carlos", "c2@x");
    gu.criarUsuario("Joao", "j@x");

    auto encontrados = gu.buscarUsuariosPorNome("Carl");
    CHECK(encontrados.size() == 2);

    CHECK_THROWS_AS(gu.buscarUsuariosPorNome("ZZZ"), UsuarioException);
}

/**
 * @brief Testa a edição de dados de um usuário.
 *
 * Verifica:
 * - edição válida de nome e e-mail;
 * - erro ao tentar utilizar e-mail já cadastrado por outro usuário;
 * - erro ao editar usuário inexistente.
 */
TEST_CASE("Editar usuario") {
    GerenciarUsuarios gu;

    auto* u = gu.criarUsuario("Eva", "e@x");
    int id = u->getId();

    CHECK(gu.editarUsuario(id, "Eva2", "e2@x"));
    CHECK(u->getNome() == "Eva2");
    CHECK(u->getEmail() == "e2@x");

    gu.criarUsuario("Olá", "o@x");
    CHECK_THROWS_AS(gu.editarUsuario(id, "X", "o@x"), UsuarioException);

    CHECK_THROWS_AS(gu.editarUsuario(999, "x", "y"), UsuarioException);
}

/**
 * @brief Testa a remoção de um usuário.
 *
 * Verifica:
 * - remoção válida;
 * - erro ao tentar remover usuário inexistente.
 */
TEST_CASE("Remover usuario") {
    GerenciarUsuarios gu;

    auto* u = gu.criarUsuario("G", "g@x");
    int id = u->getId();

    CHECK(gu.removerUsuario(id));
    CHECK_THROWS_AS(gu.removerUsuario(id), UsuarioException);
}

/**
 * @brief Testa a listagem de tarefas associadas a um usuário.
 *
 * Verifica:
 * - retorno correto das tarefas pertencentes ao usuário;
 * - erro ao consultar tarefas de usuário inexistente.
 */
TEST_CASE("Listar tarefas do usuario") {
    GerenciarUsuarios gu;
    GerenciarTarefas gt;

    auto* u = gu.criarUsuario("H", "h@x");
    int id = u->getId();

    std::time_t futuro = std::time(nullptr) + 10000;

    Tarefa* t1 = new Tarefa("T1", "desc", "aberta", futuro, id);
    Tarefa* t2 = new Tarefa("T2", "desc", "aberta", futuro, id);
    Tarefa* t3 = new Tarefa("T3", "desc", "aberta", futuro, id + 1);

    std::vector<Tarefa*> tarefas = {t1, t2, t3};

    auto lista = gu.listarTarefasDoUsuario(id, tarefas);
    CHECK(lista.size() == 2);

    CHECK_THROWS_AS(gu.listarTarefasDoUsuario(999, tarefas), UsuarioException);

    delete t1;
    delete t2;
    delete t3;
}

/**
 * @brief Testa a listagem dos grupos aos quais um usuário pertence.
 *
 * Verifica:
 * - retorno correto dos grupos do usuário;
 * - erro ao consultar grupos de usuário inexistente.
 */
TEST_CASE("Listar grupos do usuario") {
    GerenciarUsuarios gu;

    auto* u = gu.criarUsuario("I", "i@x");
    int id = u->getId();

    Grupo* g1 = new Grupo("Grupo1", "desc");
    Grupo* g2 = new Grupo("Grupo2", "desc");
    Grupo* g3 = new Grupo("Grupo3", "desc");

    g1->adicionarMembro(id);
    g2->adicionarMembro(id + 1);

    std::vector<Grupo*> grupos = {g1, g2, g3};

    auto lista = gu.listarGruposDoUsuario(id, grupos);
    CHECK(lista.size() == 1);
    CHECK(lista[0]->getNome() == "Grupo1");

    CHECK_THROWS_AS(gu.listarGruposDoUsuario(999, grupos), UsuarioException);

    delete g1;
    delete g2;
    delete g3;
}

/**
 * @brief Testa a criação de comentários em tarefas por um usuário.
 *
 * Verifica:
 * - criação válida de comentário;
 * - erro ao comentar com usuário inexistente.
 */
TEST_CASE("Criar comentario") {
    GerenciarUsuarios gu;
    GerenciarTarefas gt;

    auto* u = gu.criarUsuario("J", "j@x");
    int id = u->getId();

    std::time_t futuro = std::time(nullptr) + 10000;
    gt.adicionarTarefa("Teste", "desc", "aberta", futuro, id);
    int idT = gt.buscarIdTarefaPorTitulo("Teste");
    Tarefa* t = gt.buscarTarefa(idT);

    CHECK(gu.criarComentario(id, "Olá", t->getId(), gt));

    CHECK_THROWS_AS(gu.criarComentario(999, "x", t->getId(), gt), UsuarioException);
}