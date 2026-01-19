#ifndef SISTEMA_HPP
#define SISTEMA_HPP

#include <string>
#include <iostream>
#include <vector>

#include "Comentario.hpp"
#include "Grupo.hpp"
#include "Notificacao.hpp"
#include "Tarefa.hpp"
#include "Usuario.hpp"
#include "GerenciarUsuario.hpp"
#include "GerenciarTarefa.hpp"
#include "GerenciarGrupo.hpp"

/**
 * @class Sistema
 * @brief Representa o sistema de gerenciamento de usuários, tarefas, grupos e notificações.
 *
 * Um sistema contém um gerenciador de usuários, um gerenciador de tarefas,
 * um gerenciador de grupos e uma lista de notificações. Permite acesso para criar, editar,
 * remover e listar todos esses elementos; controla a exibição de elementos.
 */
class Sistema
{
private:
    GerenciarUsuarios gerenciadorUsuarios;    ///< Gerenciador de usuários
    GerenciarTarefas gerenciadorTarefas;      ///< Gerenciador de tarefas
    GerenciadorDeGrupo gerenciadorGrupos;     ///< Gerenciador de grupos
    std::vector<Notificacao *> _notificacoes; ///< Lista de notificações no sistema
    // Grupo grupo;

public:
    //---CONSTRUTOR E DESTRUTOR---
    /**
     * @brief  Construtor com carregamento de dados salvos
     */
    Sistema();

    /**
     * @brief  Destrutor com limpeza manual de memoria
     */
    ~Sistema();

    //---GERENCIADORES---
    /**
     * @brief  Acessa o gerenciador de tarefas do sistema.
     * @return Ponteiro para o gerenciador de tarefas do sistema.
     */
    GerenciarTarefas *gerenciarTarefas();

    /**
     * @brief Acessa o gerenciador de usuários do sistema.
     * @return Ponteiro para o gerenciador de usuários do sistema.
     */
    GerenciarUsuarios *gerenciarUsuarios();
    /**
     * @brief Acessa o gerenciador de grupos do sistema.
     * @return Ponteiro para o gerenciador de grupos do sistema.
     */
    GerenciadorDeGrupo *gerenciarGrupos();

    // Grupo* grupo();

    //---MANIPULAÇÃO DE TAREFAS---
    /**
     * @brief Printa as informações detalhadas de uma tarefa específica.
     * @param id_tarefa O ID da tarefa cujas informações serão exibidas.
     */
    void exibirInfoDeTarefa(int id_tarefa);

    /**
     * @brief Acessa uma tarefa específica pelo seu ID.
     * @param id_tarefa O ID da tarefa a ser acessada.
     * @return Tarefa* Ponteiro para a tarefa correspondente ao ID fornecido, ou
     */
    Tarefa *acessarTarefa(int id_tarefa);

    //---MANIPULAÇÃO DE USUÁRIOS---
    /**
     * @brief Exibe todas as tarefas (Titulo e Descrição) associadas a um usuário específico.
     * @param id_usuario O ID do usuário cujas tarefas serão exibidas.
     */
    void exibirTarefasDoUsuario(int id_usuario);

    /**
     * @brief Exibe todos os grupos (Titulo e Descrição) associados a um usuário específico.
     * @param id_usuario O ID do usuário cujos grupos serão exibidos.
     */
    void exibirGruposDoUsuario(int id_usuario);

    //---MANIPULAÇÃO DE GRUPOS---
    /**
     * @brief Acessa um grupo específico pelo seu ID.
     *
     * @param id_grupo O ID do grupo a ser acessado.
     * @return Grupo* Ponteiro para o grupo correspondente ao ID fornecido, ou nullptr se não encontrado.
     */
    Grupo *acessarGrupo(int id_grupo);

    //---MANIPULAÇÃO DE NOTIFICAÇÕES---
    /**
     * @brief  Transforma os objetos notificações em um array em um arquivo JSON
     *
     */
    void salvarNotificacoes() const;

    /**
     * @brief Lê dados salvos de um arquivo JSON e regenera as notificações contidas nele
     *
     */
    void carregarNotificacoes();

    /**
     * @brief Retorna todas as notificações de um usuário específico.
     * @param idUsuario O ID do usuário cujas notificações serão listadas.
     * @return std::vector<Notificacao*> Um vetor de ponteiros para os objetos Notificacao do usuário.
     */
    std::vector<Notificacao *> getNotificacoesDoUsuario(int idUsuario); // GerenciarUsuarios + Sistema

    /**
     * @brief Marca uma notificação específica como lida.
     * @param notificacao Um ponteiro para o objeto Notificacao a ser marcado como lido.
     * @return bool Retorna `true` se a notificação foi marcada como lida com sucesso, `false` caso contrário.
     */
    bool marcarNotificacaoComoLida(Notificacao *notificacao); // Sistema + Notificacao

    /**
     * @brief Marca todas as notificações de um usuário específico como lidas.
     * @param idUsuario O ID do usuário cujas notificações serão marcadas como lidas.
     * @return bool Retorna `true` se todas as notificações foram marcadas como lidas com sucesso, `false` caso contrário.
     */
    bool marcarTodasComoLidas(int idUsuario); // GerenciarUsuarios + Sistema

    /**
     * @brief Exibe todas as notificações de um usuário específico.
     * @param idUsuario O ID do usuário cujas notificações serão exibidas.
     */
    void exibirNotificacoesDoUsuario(int idUsuario); // GerenciarUsuarios + Sistema

    /**
     * @brief Gera uma nova notificação no sistema.
     * @param grupo Um ponteiro para o objeto Grupo que gerou a notificação.
     */
    void gerarNotificacao(int idDest, const Grupo *grupo); // Sistema
    /**
     * @brief Gera uma nova notificação no sistema.
     * @param tarefa Um ponteiro para o objeto Tarefa que gerou a notificação.
     */
    void gerarNotificacao(int idDest, const Tarefa *tarefa); // Sistema
    /**
     * @brief Gera uma nova notificação no sistema.
     * @param comentario Um ponteiro para o objeto Comentario que gerou a notificação.
     */
    void gerarNotificacao(int idDest, const Comentario *comentario); // Sistema

    /**
     * @brief Exibe o conteúdo de uma notificação específica.
     * @param notificacao Um ponteiro para o objeto Notificacao a ser exibido.
     */
    void exibirNotificacao(Notificacao *notificacao); // Sistema + Notificacao

    /**
     * @brief Retorna todas as notificações do sistema.
     *
     * @return std::vector<Notificacao*>
     */
    std::vector<Notificacao *> getNotificacoes();
};

#endif