#ifndef GERENCIAR_TAREFAS_HPP
#define GERENCIAR_TAREFAS_HPP

#include <vector>
#include <string>
#include <ctime>
#include <iostream>

#include "Usuario.hpp"
#include "Tarefa.hpp"
#include "Comentario.hpp"

/**
 * @class TarefaException
 * @brief Exceção específica para erros relacionados a tarefas.
 *
 * Usada para lançar mensagens de erro ao manipular tarefas.
 */
class TarefaException : public std::exception {
    std::string _msg; ///< Mensagem da exceção
public:
    /**
     * @brief Construtor parametrizado.
     * @param msg Mensagem de erro
     */
    explicit TarefaException(const std::string& msg)
        : _msg(msg) {}

    /**
     * @brief Retorna a mensagem da exceção.
     * @return Ponteiro para a mensagem
     */
    virtual const char* what() const noexcept override {
        return _msg.c_str();
    }
};

/**
 * @class GerenciarTarefas
 * @brief Classe responsável por gerenciar um conjunto de tarefas.
 *
 * Oferece funcionalidades para criar, editar, excluir, buscar, listar tarefas
 * e adicionar comentários.
 */
class GerenciarTarefas {
    friend class Grupo; ///< Classe amiga para manipulação avançada
private:
    /**< Lista de tarefas gerenciadas */
    std::vector<Tarefa> _tarefas;

public:
    // ============================
    // Construtores e Destrutor
    // ============================

    /**
     * @brief Construtor padrão.
     *
     * Inicializa a lista de tarefas vazia.
     */
    GerenciarTarefas();

    /**
     * @brief Destrutor da classe.
     *
     * Libera a memória associada às tarefas armazenadas.
     */
    ~GerenciarTarefas();

    // ============================
    // Métodos principais
    // ============================

    /**
     * @brief Adiciona uma nova tarefa ao sistema.
     * @param titulo Título da tarefa
     * @param descricao Descrição detalhada
     * @param status Status inicial
     * @param data_de_entrega Data de entrega
     * @param id_criador ID do usuário criador
     */
    void adicionarTarefa(const std::string titulo, const std::string descricao, 
                         const std::string status, std::time_t data_de_entrega, int id_criador);

    /**
     * @brief Edita uma tarefa existente.
     * @param id_tarefa ID da tarefa a ser editada
     * @param novo_titulo Novo título
     * @param nova_descricao Nova descrição
     * @param novo_status Novo status
     * @param nova_data_de_entrega Nova data de entrega
     * @return true se a edição foi bem-sucedida, false caso contrário
     */
    bool editarTarefa(int id_tarefa, const std::string novo_titulo, const std::string nova_descricao,
                      const std::string novo_status, std::time_t nova_data_de_entrega);

    /**
     * @brief Exclui uma tarefa pelo seu ID.
     * @param id_tarefa ID da tarefa
     * @return true se a tarefa foi encontrada e excluída, false caso contrário
     */
    bool excluirTarefa(int id_tarefa);

    /**
     * @brief Busca uma tarefa pelo ID.
     * @param id_tarefa ID da tarefa
     * @return Ponteiro para a tarefa encontrada ou nullptr
     */
    Tarefa* buscarTarefa(int id_tarefa);
    
    /**
     * @brief Busca uma tarefa pelo título.
     * @param titulo Título da tarefa
     * @return ID da tarefa encontrada ou -1 se não encontrada
     */
    int buscarIdTarefaPorTitulo(std::string titulo);

    /**
     * @brief Lista todas as tarefas registradas.
     */
    void listarTarefas() const;

    /**
     * @brief Retorna uma cópia do vetor de tarefas.
     * @return Vetor contendo todas as tarefas
     */
    const std::vector<Tarefa> getTarefas() const;

    /**
     * @brief Adiciona um comentário a uma tarefa.
     * @param id_autor ID do usuário que criou o comentário
     * @param texto Conteúdo do comentário
     * @param id_tarefa ID da tarefa
     * @return true se o comentário foi adicionado com sucesso
     */
    bool adicionarComentario(int id_autor, const std::string& texto, int id_tarefa);

    /**
     * @brief Lista todos os comentários de uma tarefa.
     * @param id_tarefa ID da tarefa
     */
    void listarComentarios(int id_tarefa);

    /**
     * @brief Carrega tarefas de um arquivo JSON.
     */
    void carregarTarefas();

    /**
     * @brief Salva tarefas em um arquivo JSON.
     */
    void salvarTarefas() const;
};

#endif // GERENCIAR_TAREFAS_HPP
