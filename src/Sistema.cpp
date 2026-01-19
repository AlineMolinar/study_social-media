#include "../include/Notificacao.hpp"
#include "../include/Sistema.hpp"
#include "../include/GerenciarGrupo.hpp"
#include "../include/GerenciarTarefa.hpp"
#include "../include/GerenciarUsuario.hpp"

#ifndef TESTING
#define TESTING 0
#endif

#include <iostream>
#include <ctime>
#include <vector>

/**
 * @brief  Acessa o gerenciador de tarefas do sistema.
 * @return Ponteiro para o gerenciador de tarefas do sistema.
 */
GerenciarTarefas *Sistema::gerenciarTarefas()
{
    return &gerenciadorTarefas;
}

/**
 * @brief Acessa o gerenciador de usuários do sistema.
 * @return Ponteiro para o gerenciador de usuários do sistema.
 */
GerenciarUsuarios *Sistema::gerenciarUsuarios()
{
    return &gerenciadorUsuarios;
}

/**
 * @brief Acessa o gerenciador de grupos do sistema.
 * @return Ponteiro para o gerenciador de grupos do sistema.
 */
GerenciadorDeGrupo *Sistema::gerenciarGrupos()
{
    return &gerenciadorGrupos;
}

//---CONSTRUTOR E DESTRUTOR---
/**
 * @brief  Construtor com carregamento de dados salvos
 */
Sistema::Sistema()
{

#if TESTING
    return;
#endif

    gerenciarUsuarios()->carregarUsuarios();
    gerenciarTarefas()->carregarTarefas();
    gerenciarGrupos()->carregarGrupos();
    carregarNotificacoes();
}

/**
 * @brief  Destrutor com limpeza manual de memoria
 */
Sistema::~Sistema()
{
    for (auto &notificacao : _notificacoes)
    {
        delete notificacao;
    }
}

/**
 * @brief Printa as informações detalhadas de uma tarefa específica.
 * @param id_tarefa O ID da tarefa cujas informações serão exibidas.
 */
void Sistema::exibirInfoDeTarefa(int idTarefa)
{
    Tarefa *t = gerenciarTarefas()->buscarTarefa(idTarefa);
    if (t != nullptr)
    {
        t->imprimirInfo();
    }
    else
    {
        throw std::runtime_error("Tarefa nao encontrada");
    }
}

/**
 * @brief Exibe todas as tarefas (Titulo e Descrição) associadas a um usuário específico.
 * @param id_usuario O ID do usuário cujas tarefas serão exibidas.
 */
void Sistema::exibirTarefasDoUsuario(int idUsuario)
{
    for (const auto &tarefa : gerenciarTarefas()->getTarefas())
    {
        if (tarefa.getIdCriador() == idUsuario)
        {
            std::cout << "Título: " << tarefa.getTitulo() << "\n";
            std::cout << "Descrição: " << tarefa.getDescricao() << "\n\n";
        }
    }
}

/**
 * @brief Acessa uma tarefa específica pelo seu ID.
 * @param id_tarefa O ID da tarefa a ser acessada.
 * @return Tarefa* Ponteiro para a tarefa correspondente ao ID fornecido, ou
 */
Tarefa *Sistema::acessarTarefa(int idTarefa)
{
    return gerenciarTarefas()->buscarTarefa(idTarefa);
}

/**
 * @brief Exibe todos os grupos (Titulo e Descrição) associados a um usuário específico.
 * @param id_usuario O ID do usuário cujos grupos serão exibidos.
 */
void Sistema::exibirGruposDoUsuario(int idUsuario)
{
    for (const auto &grupo : gerenciarGrupos()->getGrupos())
    {
        if (grupo.buscarMembro(idUsuario))
        {
            std::cout << "Título: " << grupo.getNome() << "\n";
            std::cout << "Descrição: " << grupo.getDescricao() << "\n\n";
        }
    }
}

/**
 * @brief Acessa um grupo específico pelo seu ID.
 *
 * @param id_grupo O ID do grupo a ser acessado.
 * @return Grupo* Ponteiro para o grupo correspondente ao ID fornecido, ou nullptr se não encontrado.
 */
Grupo *Sistema::acessarGrupo(int id_grupo)
{
    return gerenciadorGrupos.buscarGrupo(id_grupo);
}

/**
 * @brief Retorna todas as notificações de um usuário específico.
 * @param idUsuario O ID do usuário cujas notificações serão listadas.
 * @return std::vector<Notificacao*> Um vetor de ponteiros para os objetos Notificacao do usuário.
 */
std::vector<Notificacao *> Sistema::getNotificacoesDoUsuario(int idUsuario)
{
    std::vector<Notificacao *> notificacoesUsuario;
    for (const auto &notificacao : _notificacoes)
    {
        if (notificacao->getIdDestinatario() == idUsuario)
        {
            notificacoesUsuario.push_back(notificacao);
        }
    }
    return notificacoesUsuario;
}

/**
 * @brief Exibe todas as notificações de um usuário específico.
 * @param idUsuario O ID do usuário cujas notificações serão exibidas.
 */
void Sistema::exibirNotificacoesDoUsuario(int idUsuario)
{
    for (const auto &notificacao : getNotificacoesDoUsuario(idUsuario))
    {
        notificacao->exibirDados();
    }
    salvarNotificacoes();
}

/**
 * @brief Gera uma nova notificação no sistema.
 * @param grupo Um ponteiro para o objeto Grupo que gerou a notificação.
 */
void Sistema::gerarNotificacao(int idDestinatario, const Grupo *grupo)
{
    Notificacao *notificacao = new Notificacao(idDestinatario, grupo);
    _notificacoes.push_back(notificacao);
    salvarNotificacoes();
}

/**
 * @brief Gera uma nova notificação no sistema.
 * @param tarefa Um ponteiro para o objeto Tarefa que gerou a notificação.
 */
void Sistema::gerarNotificacao(int idDestinatario, const Tarefa *tarefa)
{
    Notificacao *notificacao = new Notificacao(idDestinatario, tarefa);
    _notificacoes.push_back(notificacao);
    salvarNotificacoes();
}

/**
 * @brief Gera uma nova notificação no sistema.
 * @param comentario Um ponteiro para o objeto Comentario que gerou a notificação.
 */
void Sistema::gerarNotificacao(int idDestinatario, const Comentario *comentario)
{
    Notificacao *notificacao = new Notificacao(idDestinatario, comentario);
    _notificacoes.push_back(notificacao);
    salvarNotificacoes();
}

/**
 * @brief Marca uma notificação específica como lida.
 * @param notificacao Um ponteiro para o objeto Notificacao a ser marcado como lido.
 * @return bool Retorna `true` se a notificação foi marcada como lida com sucesso, `false` caso contrário.
 */
bool Sistema::marcarNotificacaoComoLida(Notificacao *notificacao)
{
    notificacao->marcarComoLida();
    salvarNotificacoes();
    return true;
}

/**
 * @brief Marca todas as notificações de um usuário específico como lidas.
 * @param idUsuario O ID do usuário cujas notificações serão marcadas como lidas.
 * @return bool Retorna `true` se todas as notificações foram marcadas como lidas com sucesso, `false` caso contrário.
 */
bool Sistema::marcarTodasComoLidas(int idUsuario)
{
    for (const auto &notificacao : getNotificacoesDoUsuario(idUsuario))
    {
        notificacao->marcarComoLida();
    }
    salvarNotificacoes();
    return true;
}

/**
 * @brief Exibe o conteúdo de uma notificação específica.
 * @param notificacao Um ponteiro para o objeto Notificacao a ser exibido.
 */
void Sistema::exibirNotificacao(Notificacao *notificacao)
{
    notificacao->exibirDados();
    salvarNotificacoes();
}

/**
 * @brief Retorna todas as notificações do sistema.
 *
 * @return std::vector<Notificacao*>
 */
std::vector<Notificacao *> Sistema::getNotificacoes()
{
    return _notificacoes;
}

/**
 * @brief  Transforma os objetos notificações em um array em um arquivo JSON
 *
 */
void Sistema::salvarNotificacoes() const
{

#if TESTING
    return;
#endif

    std::ofstream arquivo("json/notificacoes.json");
    if (!arquivo.is_open())
    {
        return;
    }

    json j = json::array();
    for (const auto &notificacao : _notificacoes)
    {
        if (!notificacao->foiLida())
            j.push_back(notificacao->toJson());
    }
    arquivo << j.dump(4);
    arquivo.close();
}

/**
 * @brief Lê dados salvos de um arquivo JSON e regenera as notificações contidas nele
 *
 */
void Sistema::carregarNotificacoes()
{
    std::ifstream arquivo("json/notificacoes.json");
    if (!arquivo.is_open())
    {
        return;
    }

    json j;
    arquivo >> j;

    for (const auto &item : j)
    {
        int idDestinatario = item["idDestinatario"];
        char tipoFonte = item["tipoFonte"].get<std::string>()[0];
        int idFonte = item["idFonte"];
        Notificacao *notificacao = nullptr;

        if (tipoFonte == 'T')
        {
            Tarefa *tarefa = gerenciarTarefas()->buscarTarefa(idFonte);
            if (tarefa != nullptr)
            { // Verificação adicionada
                notificacao = new Notificacao(idDestinatario, tarefa);
            }
        }
        else if (tipoFonte == 'C')
        {
            Comentario *comentario = nullptr;
            for (const auto &tarefa : gerenciarTarefas()->getTarefas())
            {
                for (const auto &c : tarefa.getComentarios())
                {
                    if (c.getId() == idFonte)
                    {
                        comentario = new Comentario(c);
                        break;
                    }
                }
                if (comentario)
                    break;
            }
            if (comentario)
            {
                notificacao = new Notificacao(idDestinatario, comentario);
            }
        }
        else if (tipoFonte == 'G')
        {
            Grupo *grupo = gerenciarGrupos()->buscarGrupo(idFonte);
            if (grupo)
            {
                notificacao = new Notificacao(idDestinatario, grupo);
            }
        }

        if (notificacao)
        {
            _notificacoes.push_back(notificacao);
        }
    }
    arquivo.close();
}
