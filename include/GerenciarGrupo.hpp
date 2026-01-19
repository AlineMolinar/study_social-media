#ifndef GERENCIADOR_DE_GRUPO_HPP
#define GERENCIADOR_DE_GRUPO_HPP


#include "Grupo.hpp"
#include <vector>
#include <iostream>
#include <string>
#include "json.hpp"
using json = nlohmann::json;


/**
 * @class GerenciadorDeGrupo
 * @brief Responsável por gerenciar os grupos da rede social.
 *
 * Esta classe permite criar, buscar, editar, remover e listar grupos existentes.
 */
class GerenciadorDeGrupo {
private:
    std::vector<Grupo> _grupos;    ///< Vetor que armazena todos os grupos cadastrados.
    std::vector<int> _membros;     ///< IDs dos membros do grupo.
    std::vector<int> _tarefas;     ///< Lista de IDs das tarefas associadas ao grupo.

public:
    // --- Métodos principais ---

    /**
     * @brief Adiciona um novo grupo ao sistema.
     * @param grupo Objeto do tipo Grupo a ser adicionado.
     */
    void adicionarGrupo(const Grupo& grupo);

    /**
     * @brief Remove um grupo com base no seu ID.
     * @param idGrupo ID do grupo a ser removido.
     */
    void removerGrupo(int idGrupo);

    /**
     * @brief Busca um grupo pelo ID.
     * @param idGrupo ID do grupo procurado.
     * @return Ponteiro para o grupo encontrado, ou nullptr se não existir.
     */
    Grupo* buscarGrupo(int idGrupo);

    /**
     * @brief Busca um grupo pelo ID interno no vetor de grupos.
     * @param id ID do grupo no índice interno do vetor.
     * @return Ponteiro para o grupo encontrado, ou nullptr se não existir.
     */
    Grupo* buscarGrupoPorIdInterno(int id);

    /**
     * @brief Lista todos os grupos cadastrados.
     */
    void listarGrupos() const;

    /**
     * @brief Edita nome e descrição de um grupo existente.
     * @param idGrupo ID do grupo a ser editado.
     * @param novoNome Novo nome do grupo.
     * @param novaDescricao Nova descrição do grupo.
     */
    void editarGrupo(int idGrupo, const std::string& novoNome, const std::string& novaDescricao);

    // --- Getters ---

    /**
     * @brief Retorna o vetor de grupos cadastrados.
     * @return Vetor constante contendo os grupos.
     */
    const std::vector<Grupo>& getGrupos() const;

    /**
     * @brief Busca o ID de um grupo a partir do seu nome.
     * @param nome Nome do grupo procurado.
     * @return ID do grupo, ou -1 caso não seja encontrado.
     */
    int buscarIdGrupoPorNome(const std::string& nome) const;

    // --- Destrutor ---

    /**
     * @brief Destrutor da classe GerenciadorDeGrupo.
     */
    ~GerenciadorDeGrupo();

    /**
     * @brief Carrega os grupos armazenados no arquivo JSON.
     */
    void carregarGrupos();

    /**
     * @brief Salva os grupos cadastrados no arquivo JSON.
     */
    void salvarGrupos() const;
};

#endif


