#include "../third_party/doctest.h"

#include "../include/Sistema.hpp"
#include "../include/Usuario.hpp"
#include "../include/Tarefa.hpp"
#include "../include/Grupo.hpp"
#include "../include/Comentario.hpp"
#include <string>

/**
 * @test Testa a criação de usuários.
 *
 * Verifica:
 * - acesso ao gerenciador;
 * - chamada de funções do gerenciador.
 * - Geração dos usuarios com nome e email corretos.
 */
TEST_CASE("GerenciarUsuarios: criar usuários")
{
    GerenciarUsuarios GU;

    Usuario *u1 = GU.criarUsuario("Alice", "alice@gmail.com");
    Usuario *u2 = GU.criarUsuario("Bob", "bob@gmail.com");

    REQUIRE(u1 != nullptr);
    REQUIRE(u2 != nullptr);

    CHECK(u1->getNome() == "Alice");
    CHECK(u2->getNome() == "Bob");

    CHECK(GU.emailExistente("alice@gmail.com") == true);
    CHECK(GU.emailExistente("naoexiste@gmail.com") == false);
}

/**
 * @test Testa verificação de email de usuários.
 *
 * Verifica:
 * - Se impediu duplicidade de emails.
 */
TEST_CASE("GerenciarUsuarios: nao permitir email duplicado")
{
    GerenciarUsuarios GU;

    GU.criarUsuario("Alice", "alice@gmail.com");

    CHECK_THROWS_WITH(
        GU.criarUsuario("Outra Alice", "alice@gmail.com"),
        "Email ja cadastrado: alice@gmail.com");
}

/**
 * @test Testa o a busca e remoção no gerenciador de usuários.
 *
 * Verifica:
 * - busca baseada em Id.
 * - remoção de usuários dado Id
 */
TEST_CASE("GerenciarUsuarios: busca por ID e remoção")
{
    GerenciarUsuarios GU;

    Usuario *u1 = GU.criarUsuario("Alice", "alice@gmail.com");
    REQUIRE(u1 != nullptr);

    int id = u1->getId();
    CHECK(GU.buscarUsuarioPorId(id) == u1);

    CHECK(GU.removerUsuario(id) == true);

    CHECK_THROWS_WITH(
        GU.buscarUsuarioPorId(id),
        doctest::Contains("nao encontrado"));
}

/**
 * @test Testa o adição e busca de tarefas.
 *
 * Verifica:
 * - adição e busca baseada em Id.
 */
TEST_CASE("GerenciarTarefas: adicionar e buscar tarefa")
{
    GerenciarTarefas GT;
    std::time_t agora = std::time(nullptr);

    CHECK_THROWS_WITH(
        GT.adicionarTarefa("Estudar", "Ler capítulos", "aberta", agora - 10, 1),
        doctest::Contains("futura"));

    GT.adicionarTarefa("Estudar", "Ler capítulos", "aberta", agora + 10, 1);

    int id = GT.buscarIdTarefaPorTitulo("Estudar");
    Tarefa *t = GT.buscarTarefa(id);
    REQUIRE(t != nullptr);

    CHECK(t->getTitulo() == "Estudar");
    CHECK(t->getDescricao() == "Ler capítulos");
    CHECK(t->getIdCriador() == 1);
}

/**
 * @test Testa edição de tarefas.
 *
 * Verifica:
 * - alteração de dados, antes e depois.
 */
TEST_CASE("GerenciarTarefas: editar tarefa")
{
    GerenciarTarefas GT;
    std::time_t agora = std::time(nullptr);

    GT.adicionarTarefa("Velho", "descrição", "aberta", agora + 10, 1);
    int id = GT.buscarIdTarefaPorTitulo("Velho");

    CHECK_THROWS_WITH(
        GT.editarTarefa(id, "Novo", "desc", "aberta", agora - 10),
        doctest::Contains("futura"));

    bool ok = GT.editarTarefa(id, "Novo Título", "Nova desc", "concluída", agora + 1000);

    CHECK(ok == true);

    Tarefa *t = GT.buscarTarefa(id);

    REQUIRE(t != nullptr);
    CHECK(t->getTitulo() == "Novo Título");
    CHECK(t->getDescricao() == "Nova desc");
    CHECK(t->getStatus() == "concluída");
}

/**
 * @test Testa remoção de tarefas.
 *
 * Verifica:
 * - antes e depois.
 */
TEST_CASE("GerenciarTarefas: excluir tarefa")
{
    GerenciarTarefas GT;
    std::time_t agora = std::time(nullptr);

    GT.adicionarTarefa("Teste", "desc", "aberta", agora + 10, 1);
    int id = GT.buscarIdTarefaPorTitulo("Teste");

    CHECK(GT.buscarTarefa(id) != nullptr);

    CHECK(GT.excluirTarefa(id) == true);

    CHECK(GT.buscarTarefa(id) == nullptr);
}

/**
 * @test Testa funcionamento básico de usuário+tarefa via sistema.
 *
 * Verifica:
 * - funcionamento efetivo usando somente chamadas do sistema.
 */
TEST_CASE("Sistema: integração básica usuário + tarefa")
{
    Sistema sistema;

    Usuario *u = sistema.gerenciarUsuarios()->criarUsuario("Alice", "alice@gmail.com");
    REQUIRE(u != nullptr);

    std::time_t agora = std::time(nullptr);

    CHECK_THROWS_WITH(
        sistema.gerenciarTarefas()->adicionarTarefa("Errada", "desc", "aberta", agora - 10, u->getId()),
        doctest::Contains("futura"));

    sistema.gerenciarTarefas()->adicionarTarefa(
        "Arrumar Quarto", "Limpar e guardar", "aberta", agora + 10, u->getId());
    int id = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo("Arrumar Quarto");

    Tarefa *t = sistema.gerenciarTarefas()->buscarTarefa(id);
    REQUIRE(t != nullptr);

    CHECK(t->getTitulo() == "Arrumar Quarto");
    CHECK(t->getIdCriador() == u->getId());
}

/**
 * @test Testa o o básico de notificações.
 *
 * Verifica:
 * - Geração de notificação qualquer
 * - adição ao vetor _notificacoes
 */
TEST_CASE("Sistema: notificações funcionando")
{
    Sistema sistema;

    Usuario *u = sistema.gerenciarUsuarios()->criarUsuario("Alice", "alice@gmail.com");
    REQUIRE(u != nullptr);

    CHECK_THROWS_WITH(
        sistema.gerenciarUsuarios()->criarUsuario("Alice2", "alice@gmail.com"),
        doctest::Contains("Email"));

    std::time_t agora = std::time(nullptr);

    sistema.gerenciarTarefas()->adicionarTarefa(
        "Lavar louça", "Urgente", "aberta", agora + 10, u->getId());
    int id = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo("Lavar louça");

    Tarefa *t = sistema.gerenciarTarefas()->buscarTarefa(id);
    CHECK(t != nullptr);

    sistema.gerarNotificacao(u->getId(), t);

    auto notifs = sistema.getNotificacoesDoUsuario(u->getId());

    REQUIRE(notifs.size() == 1);
    CHECK(notifs[0]->getIdDestinatario() == u->getId());
}

/**
 * @test Testa o acesso ao gerenciador de grupos
 *
 * Verifica:
 * - Geração de grupo
 */
TEST_CASE("Gerenciar Grupo: funcionalidades de grupo")
{
    Sistema sistema;
    Usuario *u = sistema.gerenciarUsuarios()->criarUsuario("Charlie", "charlie@gmail.com");
    Grupo grupo("Grupo estudos", "Física");
    sistema.gerenciarGrupos()->adicionarGrupo(grupo);

    int idGrupo = sistema.gerenciarGrupos()->getGrupos().back().getId();
    Grupo *g = sistema.acessarGrupo(idGrupo);
    CHECK(g != nullptr);
    CHECK(g->getNome() == "Grupo estudos");

    sistema.exibirGruposDoUsuario(u->getId());
}

/**
 * @test Testa o funcionamento de notificações.
 *
 * Verifica:
 * - Geração de notificação atrelada a tarefa;
 * - Geração de notificação atrelada a grupo;
 * - Geração de notificação atrelada a comentário;
 * - Acesso a notificações de um usuário específico;
 * - Marcar tarefas como lidas
 */
TEST_CASE("Sistema: cobertura completa notificacoes")
{
    Sistema sistema;
    Usuario *u1 = sistema.gerenciarUsuarios()->criarUsuario("Dave", "dave@gmail.com");
    Usuario *u2 = sistema.gerenciarUsuarios()->criarUsuario("Eve", "eve@gmail.com");

    std::time_t agora = std::time(nullptr);
    sistema.gerenciarTarefas()->adicionarTarefa("Task 1", "Desc", "aberta", agora + 100, u1->getId());
    int idTask = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo("Task 1");
    Tarefa *tarefa = sistema.acessarTarefa(idTask);

    Grupo novo("Grupo Cálculo", "TM2");
    sistema.gerenciarGrupos()->adicionarGrupo(novo);
    int idGrupo = sistema.gerenciarGrupos()->getGrupos().back().getId();
    Grupo *grupo = sistema.acessarGrupo(idGrupo);

    Comentario com(u1->getId(), "Comentario Teste", idTask);

    sistema.gerarNotificacao(u2->getId(), tarefa);
    sistema.gerarNotificacao(u2->getId(), grupo);
    sistema.gerarNotificacao(u2->getId(), &com);

    auto notifs = sistema.getNotificacoesDoUsuario(u2->getId());
    CHECK(notifs.size() == 3);

    CHECK(notifs[0]->foiLida() == false);
    sistema.marcarNotificacaoComoLida(notifs[0]);
    CHECK(notifs[0]->foiLida() == true);

    sistema.exibirNotificacao(notifs[0]);

    sistema.marcarTodasComoLidas(u2->getId());

    auto notifsAtualizadas = sistema.getNotificacoesDoUsuario(u2->getId());
    for (auto n : notifsAtualizadas)
    {
        CHECK(n->foiLida() == true);
    }

    sistema.exibirNotificacoesDoUsuario(u2->getId());
}

/**
 * @test Testa os metodos de exibição de dados do sistema
 *
 *
 */
TEST_CASE("Sistema: metodos de exibicao")
{
    Sistema sistema;
    Usuario *u = sistema.gerenciarUsuarios()->criarUsuario("Frank", "frank@gmail.com");
    std::time_t agora = std::time(nullptr);

    sistema.gerenciarTarefas()->adicionarTarefa("DisplayTest", "Desc", "aberta", agora + 100, u->getId());
    int idTask = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo("DisplayTest");

    sistema.exibirInfoDeTarefa(idTask);
    sistema.exibirTarefasDoUsuario(u->getId());
}