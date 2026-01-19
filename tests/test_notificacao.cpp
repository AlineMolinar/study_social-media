
#include "../third_party/doctest.h"

#include "../include/Notificacao.hpp"
#include "../include/Tarefa.hpp"
#include "../include/Comentario.hpp"
#include "../include/Grupo.hpp"

#include <ctime>

/**
 * @test Testa o funcionamento de notificações de tarefa.
 *
 * Verifica:
 * - Geração de notificação atrelada a tarefa;
 * - acesso a dados da tarefa via wrapper
 * - acesso a metodos de visualização de dados
 */
TEST_CASE("Notificacao criada a partir de uma Tarefa")
{
    std::time_t futura = std::time(nullptr) + 86400;
    Tarefa tarefa(
        "Comprar material",
        "Comprar papéis para impressão",
        "Em andamento",
        futura,
        7);

    Notificacao notif(10, &tarefa);

    CHECK(notif.getIdDestinatario() == 10);

    CHECK(notif.getWrapper()->getTipo() == 'T');
    CHECK(notif.getWrapper()->getDados() == "A tarefa " + tarefa.getTitulo() + " foi adicionada a um grupo que voce participa.");
    CHECK(notif.getWrapper()->getIdFonte() == tarefa.getId());

    CHECK_FALSE(notif.foiLida());

    notif.marcarComoLida();
    CHECK(notif.foiLida());
}

/**
 * @test Testa o funcionamento de notificações de comentario.
 *
 * Verifica:
 * - Geração de notificação atrelada a comentario;
 * - acesso a dados do comentario via wrapper
 * - acesso a metodos de visualização de dados
 */
TEST_CASE("Notificacao criada a partir de um Comentario")
{
    Comentario comentario(3, "Precisa revisar o texto!", 9);

    Notificacao notif(11, &comentario);

    CHECK(notif.getIdDestinatario() == 11);
    CHECK(notif.getWrapper()->getTipo() == 'C');
    CHECK(notif.getWrapper()->getDados() == "Comentário em tarefa de ID " + std::to_string(comentario.getIdTarefa()) + " \"" + comentario.getTexto() + "\"");
    CHECK(notif.getWrapper()->getIdFonte() == comentario.getId());
    CHECK_FALSE(notif.foiLida());
}

/**
 * @test Testa o funcionamento de notificações de grupo.
 *
 * Verifica:
 * - Geração de notificação atrelada a grupo;
 * - acesso a dados do grupo via wrapper
 * - acesso a metodos de visualização de dados
 */
TEST_CASE("Notificacao criada a partir de um Grupo")
{

    Grupo grupo("Equipe de Design", "Grupo responsável pela identidade visual");
    Notificacao notif(12, &grupo);

    CHECK(notif.getIdDestinatario() == 12);
    CHECK(notif.getWrapper()->getTipo() == 'G');
    CHECK(notif.getWrapper()->getDados() == "Foi adicionado(a) ao grupo " + grupo.getNome());
    CHECK(notif.getWrapper()->getIdFonte() == grupo.getId());
}