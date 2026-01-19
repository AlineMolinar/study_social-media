/**
 * @file tests_sistema.cpp
 * @brief Testes de integração do Sistema utilizando o framework doctest.
 *
 * Este arquivo valida o funcionamento conjunto das classes:
 * - Usuario
 * - Grupo
 * - Tarefa
 * - Sistema
 *
 * Inclui testes de criação, busca, adição de comentários, manipulação de grupos
 * e validação de regras de negócio.
 */

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "../include/Usuario.hpp"
#include "../include/GerenciarUsuario.hpp"
#include "../include/GerenciarGrupo.hpp"
#include "../include/GerenciarTarefa.hpp"

#define TESTING 1
#include "../include/Sistema.hpp"

/**
 * @test Testa a criação de usuários dentro do sistema.
 *
 * Verifica:
 * - criação de usuário válida;
 * - preenchimento correto dos campos;
 * - detecção de duplicidade pelo e-mail.
 */
TEST_CASE("Criar usuario no sistema") {
    Sistema s;

    Usuario* u = s.gerenciarUsuarios()->criarUsuario("Aline", "aline@gmail.com");

    REQUIRE(u != nullptr);
    CHECK(u->getNome() == "Aline");
    CHECK(u->getEmail() == "aline@gmail.com");

    CHECK_THROWS_WITH(
        s.gerenciarUsuarios()->criarUsuario("Aline", "aline@gmail.com"),
        doctest::Contains("Email")
    );
}

/**
 * @test Testa a criação e armazenamento de grupos no sistema.
 *
 * Verifica:
 * - a adição de um grupo;
 * - se o nome é preservado corretamente.
 */
TEST_CASE("Criar grupo no sistema") {
    Sistema s;

    Grupo g("Estudos", "Grupo de estudos");
    s.gerenciarGrupos()->adicionarGrupo(g);

    auto grupos = s.gerenciarGrupos()->getGrupos();
    
    CHECK(grupos[0].getNome() == "Estudos");
}

/**
 * @test Testa o fluxo de criação de tarefas.
 *
 * Verifica:
 * - rejeição de tarefas com data de entrega não futura;
 * - criação correta de tarefa válida;
 * - busca e recuperação do objeto criado.
 */
TEST_CASE("Criar tarefa") {
    Sistema s;

    // precisa de usuário criador
    Usuario* u = s.gerenciarUsuarios()->criarUsuario("Joao", "joao@email.com");

    time_t agora = time(nullptr);

    CHECK_THROWS_WITH(
        s.gerenciarTarefas()->adicionarTarefa(
            "T1", "Desc", "Aberta", agora, u->getId()
        ),
        doctest::Contains("futura")
    );

    // criar tarefa válida
    s.gerenciarTarefas()->adicionarTarefa(
        "T1", "Desc", "Aberta", agora + 5, u->getId()
    );

    int id = s.gerenciarTarefas()->buscarIdTarefaPorTitulo("T1");
    auto* t = s.gerenciarTarefas()->buscarTarefa(id);

    REQUIRE(t != nullptr);
    CHECK(t->getTitulo() == "T1");
    CHECK(t->getStatus() == "Aberta");
}

/**
 * @test Testa a adição de comentários a uma tarefa.
 *
 * Verifica:
 * - adição de comentário válida;
 * - armazenamento correto no vetor interno;
 * - preservação do texto.
 */
TEST_CASE("Adicionar comentario em tarefa") {
    Sistema s;

    auto* u = s.gerenciarUsuarios()->criarUsuario("Maria", "maria@email.com");

    time_t agora = time(nullptr);

    s.gerenciarTarefas()->adicionarTarefa(
        "Tarefa A",
        "Descricao",
        "Aberta",
        agora + 5,
        u->getId()
    );

    int idT = s.gerenciarTarefas()->buscarIdTarefaPorTitulo("Tarefa A");

    CHECK(s.gerenciarTarefas()->adicionarComentario(
        u->getId(),
        "Primeiro comentario!",
        idT
    ) == true);

    auto* t = s.gerenciarTarefas()->buscarTarefa(idT);
    CHECK(t->getComentarios().size() == 1);
    CHECK(t->getComentarios()[0].getTexto() == "Primeiro comentario!");
}

/**
 * @test Testa a adição de membros a um grupo.
 *
 * Verifica:
 * - criação de usuário;
 * - criação e recuperação de grupo;
 * - adição do membro;
 * - verificação do ID armazenado.
 */
TEST_CASE("Adicionar membro ao grupo") {
    Sistema s;

    auto* u = s.gerenciarUsuarios()->criarUsuario("Carlos", "c@gmail.com");

    Grupo g("Dev", "Time dev");
    s.gerenciarGrupos()->adicionarGrupo(g);

    int idGrupo = s.gerenciarGrupos()->buscarIdGrupoPorNome("Dev");
    Grupo* ptr = s.gerenciarGrupos()->buscarGrupo(idGrupo);

    REQUIRE(ptr != nullptr);

    ptr->adicionarMembro(u->getId());

    auto membros = ptr->getMembros();

    CHECK(membros.size() == 1);
    CHECK(membros[0] == u->getId());
}

/**
 * @test Testa a exclusão de usuários no sistema.
 *
 * Verifica:
 * - remoção bem-sucedida;
 * - tentativa de buscar um ID removido deve gerar exceção.
 */
TEST_CASE("Excluir usuario") {
    Sistema s;
    auto* u = s.gerenciarUsuarios()->criarUsuario("Rafa", "r@gmail.com");
    int id = u->getId();

    CHECK(s.gerenciarUsuarios()->removerUsuario(id) == true);

    CHECK_THROWS_AS(
        s.gerenciarUsuarios()->buscarUsuarioPorId(id),
        UsuarioException
    );
}