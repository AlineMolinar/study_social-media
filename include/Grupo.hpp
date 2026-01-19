#ifndef GRUPO_HPP
#define GRUPO_HPP
#include "Usuario.hpp"
#include "Tarefa.hpp"

#include <string>
#include <vector>
#include <iostream>
#include "json.hpp"
using json = nlohmann::json;

class GerenciarUsuarios; 
class GerenciarTarefas;

/**
 * @class Grupo
 * @brief Representa um grupo de estudo na rede social.
 *
 * Cada grupo possui um nome, uma descrição, uma lista de membros (IDs de usuários)
 * e uma lista de tarefas associadas.
 */
class Grupo {
private:
    int _id;                                   ///< Identificador único do grupo
    static int _prox_id;                       ///< Próximo ID disponível para novos grupos
    std::string _nome;                         ///< Nome do grupo
    std::string _descricao;                    ///< Descrição do grupo
    std::vector<int> _membros;                 ///< Lista de IDs dos membros do grupo
    std::vector<int> _tarefas;                 ///< Lista de IDs das tarefas do grupo

public:

    // --- Construtores ---

    /**
     * @brief Constrói um novo grupo com nome e descrição.
     * @param nome Nome do grupo.
     * @param descricao Descrição do grupo.
     */
    Grupo(const std::string& nome, const std::string& descricao);

    /**
     * @brief Construtor padrão.
     */
    Grupo();


    // --- Getters ---

    /**
     * @brief Retorna o ID do grupo.
     * @return int ID do grupo.
     */
    int getId() const;

    /**
     * @brief Retorna o nome do grupo.
     * @return std::string Nome do grupo.
     */
    std::string getNome() const;

    /**
     * @brief Retorna a descrição do grupo.
     * @return std::string Descrição do grupo.
     */
    std::string getDescricao() const;

    /**
     * @brief Retorna a lista de IDs dos membros do grupo.
     * @return std::vector<int> Vetor de IDs.
     */
    std::vector<int> getMembros() const;

    /**
     * @brief Retorna a lista de IDs das tarefas do grupo.
     * @return std::vector<int> Vetor de IDs.
     */
    std::vector<int> getTarefas() const;


    // --- Setters ---

    /**
     * @brief Define um novo nome para o grupo.
     * @param novoNome Novo nome.
     */
    void setNome(const std::string& novoNome);

    /**
     * @brief Define uma nova descrição para o grupo.
     * @param novaDescricao Nova descrição.
     */
    void setDescricao(const std::string& novaDescricao);


    // --- Métodos principais (operções em membros e tarefas) ---

    /**
     * @brief Adiciona um usuário ao grupo.
     * @param idUsuario ID do usuário a ser adicionado.
     */
    void adicionarMembro(int idUsuario);

    /**
     * @brief Remove um usuário do grupo.
     * @param idUsuario ID do usuário a ser removido.
     */
    void removerMembro(int idUsuario);

    /**
     * @brief Verifica se um membro está no grupo.
     * @param idUsuario ID do usuário.
     * @return true se estiver, false caso contrário.
     */
    bool buscarMembro(int idUsuario) const;

    /**
     * @brief Lista os membros do grupo com auxílio do gerenciador de usuários.
     * @param gerUsuarios Ponteiro para GerenciarUsuarios.
     */
    void listarMembros(const GerenciarUsuarios* gerUsuarios) const;

    /**
     * @brief Substitui um membro por outro.
     * @param idAntigo ID atual.
     * @param idNovo ID substituto.
     */
    void editarMembro(int idAntigo, int idNovo);


    /**
     * @brief Adiciona uma tarefa ao grupo.
     * @param idTarefa ID da tarefa.
     */
    void adicionarTarefa(int idTarefa);

    /**
     * @brief Remove uma tarefa do grupo.
     * @param idTarefa ID da tarefa a ser removida.
     */
    void removerTarefa(int idTarefa);

    /**
     * @brief Verifica se uma tarefa pertence ao grupo.
     * @param idTarefa ID da tarefa.
     * @return true se existir, false caso contrário.
     */
    bool buscarTarefa(int idTarefa) const;

    /**
     * @brief Lista todas as tarefas do grupo.
     * @param gerTarefas Ponteiro para GerenciarTarefas.
     */
    void listarTarefas(GerenciarTarefas* gerTarefas) const;

    /**
     * @brief Altera uma tarefa substituindo seu ID.
     * @param idAntigo ID atual.
     * @param idNovo ID substituto.
     */
    void editarTarefa(int idAntigo, int idNovo);


    // --- Destrutor ---

    /**
     * @brief Destrutor do grupo.
     */
    ~Grupo();


    // --- JSON: Serialização e Desserialização ---

    /**
     * @brief Converte o objeto Grupo para JSON.
     * @return json Representação JSON contendo todos os dados do grupo.
     */
    json toJson() const;

    /**
     * @brief Reconstrói o grupo a partir de um JSON.
     * @param j Objeto JSON contendo os dados do grupo.
     */
    void fromJson(const json& j);

    /**
     * @brief Define manualmente o ID do grupo.
     * @param id Novo ID.
     */
    void setId(int id) { _id = id; }

    /**
     * @brief Define o próximo ID disponível para criação de novos grupos.
     * @param proxId Novo próximo ID.
     */
    static void setProxId(int proxId) { _prox_id = proxId; }
};

#endif
