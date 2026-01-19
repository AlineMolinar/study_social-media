#ifndef COMENTARIO_HPP
#define COMENTARIO_HPP

#include <string>
#include <ctime>
#include <iostream>
#include "json.hpp"
using json = nlohmann::json;

/**
 * @class Comentario
 * @brief Representa um comentário feito por um usuário em uma tarefa dentro da rede social de estudos.
 *
 * Cada comentário possui:
 * - um autor (identificado por ID)
 * - um texto
 * - uma data/hora de criação
 * - uma tarefa associada
 *
 * O comentário pode ser exibido, editado e deletado.
 */
class Comentario
{
private:
    int _id;               ///< Identificador único do comentário
    int _idAutor;          ///< ID do usuário que fez o comentário
    static int _prox_id;   ///< Próximo ID disponível para novos comentários
    std::string _texto;    ///< Conteúdo textual do comentário
    std::time_t _dataHora; ///< Data e hora de criação do comentário
    int _idTarefa;         ///< ID da tarefa à qual o comentário está associado
    bool _ativo;           ///< Indica se o comentário está ativo ou foi deletado

public:
    // --- Construtor ---

    /**
     * @brief Constrói um novo comentário.
     * @param idAutor ID do autor do comentário.
     * @param texto Conteúdo do comentário.
     * @param idTarefa ID da tarefa relacionada.
     */
    Comentario(int idAutor, const std::string &texto, int idTarefa);

    /**
     * @brief Construtor padrão.
     */
    Comentario();

    // --- Getters ---

    /**
     * @brief Retorna o ID do comentário.
     * @return int ID do comentário.
     */
    int getId() const;

    /**
     * @brief Retorna o ID do autor do comentário.
     * @return int ID do autor.
     */
    int getIdAutor() const;

    /**
     * @brief Retorna o texto do comentário.
     * @return std::string Texto do comentário.
     */
    std::string getTexto() const;

    /**
     * @brief Retorna a data/hora de criação.
     * @return std::time_t Timestamp do comentário.
     */
    std::time_t getDataHora() const;

    /**
     * @brief Retorna o ID da tarefa associada ao comentário.
     * @return int ID da tarefa.
     */
    int getIdTarefa() const;

    /**
     * @brief Indica se o comentário está ativo.
     * @return true se ativo, false se deletado.
     */
    bool estaAtivo() const;

    // --- Setters ---

    /**
     * @brief Define um novo texto para o comentário.
     * @param novoTexto Novo conteúdo textual.
     */
    void setTexto(const std::string &novoTexto);

    /**
     * @brief Define um novo autor para o comentário.
     * @param novoIdAutor ID do novo autor.
     */
    void setIdAutor(int novoIdAutor);

    /**
     * @brief Define nova tarefa associada ao comentário.
     * @param novoIdTarefa ID da nova tarefa.
     */
    void setIdTarefa(int novoIdTarefa);

    // --- Métodos principais ---

    /**
     * @brief Exibe o comentário formatado no terminal.
     */
    void exibir() const;

    /**
     * @brief Edita o texto do comentário.
     * @param novoTexto Novo conteúdo textual.
     */
    void editar(const std::string &novoTexto);

    /**
     * @brief Marca o comentário como deletado.
     */
    void deletar();

    // --- Destrutor ---

    /**
     * @brief Destrutor do objeto Comentario.
     */
    ~Comentario();

    // --- Serialização com JSON ---

    /**
     * @brief Converte o comentário para uma estrutura JSON.
     * @return json Objeto JSON contendo os dados do comentário.
     */
    json toJson() const;

    /**
     * @brief Carrega os dados do comentário a partir de um JSON.
     * @param j Objeto JSON contendo os campos do comentário.
     */
    void fromJson(const json &j);

    /**
     * @brief Define manualmente o ID do comentário.
     * @param id Novo ID.
     */
    void setId(int id) { _id = id; }

    /**
     * @brief Define manualmente o próximo ID global de comentários.
     * @param proxId Novo valor de próximo ID.
     */
    static void setProxId(int proxId) { _prox_id = proxId; }
};

#endif
