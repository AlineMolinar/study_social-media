#ifndef TAREFA_HPP
#define TAREFA_HPP

#include <iostream>
#include <string>
#include <vector>
#include <ctime>

#include "Comentario.hpp"
#include "Usuario.hpp"
#include "json.hpp"
using json = nlohmann::json;

/**
 * @class Tarefa
 * @brief Classe responsável por armazenar e gerenciar informações de uma tarefa.
 *
 * A classe Tarefa representa uma tarefa do sistema, contendo informações como
 * ID, título, descrição, status, data de entrega, ID do usuário criador e comentários.
 * Também oferece suporte à serialização e desserialização JSON.
 */
class Tarefa {
    // ============================
    // Atributos privados
    // ============================
private:
    /**< Identificador único da tarefa */
    int _id_tarefa;

    /**< Contador estático que armazena o próximo ID disponível */
    static int _prox_id;

    /**< Título da tarefa */
    std::string _titulo;

    /**< Descrição detalhada da tarefa */
    std::string _descricao;

    /**< Status atual da tarefa (ex: "Em andamento", "Concluída") */
    std::string _status;

    /**< Data e hora de entrega da tarefa */
    std::time_t _data_de_entrega;

    /**< ID do usuário que criou a tarefa */
    int _id_usuario_criador;

    /**< Lista de comentários associados à tarefa */
    std::vector<Comentario> _comentarios;

public:
    // ============================
    // Construtores e Destrutor
    // ============================

    /**
     * @brief Construtor padrão.
     *
     * Inicializa a tarefa com valores padrão e atribui um ID único automaticamente.
     */
    Tarefa();

    /**
     * @brief Construtor parametrizado.
     *
     * Cria uma tarefa com título, descrição, status, data de entrega e ID do criador.
     *
     * @param titulo Título da tarefa
     * @param descricao Descrição detalhada da tarefa
     * @param status Status inicial da tarefa
     * @param data_de_entrega Data de entrega da tarefa
     * @param id_criador ID do usuário criador
     */
    Tarefa(const std::string titulo, const std::string descricao, 
           const std::string status, std::time_t data_de_entrega, int id_criador);

    /**
     * @brief Destrutor da classe Tarefa.
     *
     * Libera recursos, caso necessário.
     */
    ~Tarefa();

    // ============================
    // Getters
    // ============================

    /**< Retorna o ID da tarefa */
    int getId() const;

    /**< Retorna o título da tarefa */
    std::string getTitulo() const;

    /**< Retorna a descrição da tarefa */
    std::string getDescricao() const;

    /**< Retorna o status da tarefa */
    std::string getStatus() const;

    /**< Retorna a data de entrega da tarefa */
    std::time_t getDataDeEntrega() const;

    /**< Retorna o ID do usuário criador */
    int getIdCriador() const;

    /**< Retorna uma referência constante para o vetor de comentários */
    const std::vector<Comentario>& getComentarios() const;

    // ============================
    // Setters
    // ============================

    /**
     * @brief Atualiza o título da tarefa.
     * @param novo_titulo Novo título
     */
    void setTitulo(const std::string& novo_titulo);

    /**
     * @brief Atualiza a descrição da tarefa.
     * @param nova_descricao Nova descrição
     */
    void setDescricao(const std::string& nova_descricao);

    /**
     * @brief Atualiza o status da tarefa.
     * @param novo_status Novo status
     */
    void setStatus(const std::string& novo_status);

    /**
     * @brief Atualiza a data de entrega da tarefa.
     * @param nova_data_de_entrega Nova data de entrega
     */
    void setDataDeEntrega(std::time_t nova_data_de_entrega);

    // ============================
    // Métodos principais
    // ============================

    /**
     * @brief Adiciona um novo comentário à tarefa.
     *
     * Cria um comentário e adiciona à lista interna.
     *
     * @param id_autor ID do usuário que criou o comentário
     * @param texto Conteúdo do comentário
     * @param id_tarefa ID da tarefa
     * @return true se o comentário foi adicionado com sucesso
     */
    bool adicionarComentario(int id_autor, const std::string& texto, int id_tarefa);

    /**
     * @brief Imprime todas as informações da tarefa no console.
     */
    void imprimirInfo() const;

    // ============================
    // Serialização JSON
    // ============================

    /**
     * @brief Converte a tarefa para JSON.
     * @return json Objeto JSON com os dados da tarefa
     */
    json toJson() const;

    /**
     * @brief Preenche os atributos da tarefa a partir de um objeto JSON.
     * @param j Objeto JSON contendo os dados da tarefa
     */
    void fromJson(const json& j);

    // ============================
    // Métodos auxiliares
    // ============================

    /**
     * @brief Define manualmente o ID da tarefa.
     * @param id Novo ID
     */
    void setId(int id) { _id_tarefa = id; }

    /**
     * @brief Define o próximo ID disponível para tarefas.
     * @param proxId Novo valor do contador
     */
    static void setProxId(int proxId) { _prox_id = proxId; }
};

#endif // TAREFA_HPP
