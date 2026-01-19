#ifndef GERENCIARUSUARIOS_HPP
#define GERENCIARUSUARIOS_HPP

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include "json.hpp"
using json = nlohmann::json;

#include "Usuario.hpp"
#include "Tarefa.hpp"
#include "Comentario.hpp"
#include "Grupo.hpp"
#include "Notificacao.hpp"
#include "GerenciarTarefa.hpp"

/**
 * @class UsuarioException
 * @brief Exceção personalizada utilizada para erros relacionados a operações de usuários.
 *
 * Esta classe permite diferenciar exceções específicas de usuário das demais
 * exceções padrão da aplicação.
 */
class UsuarioException : public std::exception {
    std::string _msg;
public:
    /**
     * @brief Construtor que recebe uma mensagem de erro.
     * @param msg Texto explicativo da exceção.
     */
    explicit UsuarioException(const std::string& msg)
        : _msg(msg) {}

    /**
     * @brief Retorna a mensagem de erro armazenada.
     * @return const char* Mensagem da exceção.
     */
    virtual const char* what() const noexcept override {
        return _msg.c_str();
    }
};

/**
 * @class GerenciarUsuarios
 * @brief Classe que administra todos os usuários do sistema.
 *
 * Realiza operações de cadastro, remoção, edição, busca e também coordena
 * ações realizadas pelos usuários como criação de comentários, interação com tarefas
 * e grupos.
 */
class GerenciarUsuarios {
    friend class Grupo;

    std::vector<Usuario*> _usuarios; /**< Lista interna contendo ponteiros para todos os usuários. */

    /**
     * @brief Busca interna por um usuário a partir do ID.
     *
     * Utilizada por outros métodos para localizar rapidamente um usuário específico.
     *
     * @param id ID do usuário a ser procurado.
     * @return Usuario* Ponteiro para o usuário encontrado ou nullptr caso não exista.
     */
    Usuario* buscarUsuarioPorIdInterno(int id) const;

public:

    /**
     * @brief Construtor padrão.
     *
     * Inicializa o gerenciador com a lista interna vazia.
     */
    GerenciarUsuarios() = default;

    /**
     * @brief Destrutor da classe.
     *
     * Libera toda memória alocada dinamicamente pelos objetos Usuario armazenados.
     */
    ~GerenciarUsuarios();

    /**
     * @brief Cria um novo usuário e o adiciona ao sistema.
     *
     * Realiza verificação de unicidade do e-mail antes da criação.
     *
     * @param nome Nome do usuário.
     * @param email Email do usuário (deve ser único).
     * @return Usuario* Ponteiro para o novo usuário criado.
     * @throws UsuarioException Caso o e-mail já esteja cadastrado.
     */
    Usuario* criarUsuario(const std::string& nome, const std::string& email);

    /**
     * @brief Remove um usuário através do seu ID.
     *
     * Libera memória do usuário removido.
     *
     * @param id ID do usuário a ser removido.
     * @return bool Retorna true se a remoção for bem-sucedida.
     * @throws UsuarioException Caso o usuário não exista.
     */
    bool removerUsuario(int id);

    /**
     * @brief Edita nome e email de um usuário existente.
     *
     * Verifica conflito de e-mail e existência do usuário.
     *
     * @param id ID do usuário a ser editado.
     * @param novoNome Novo nome.
     * @param novoEmail Novo email (deve ser único).
     * @return bool Retorna true se editado com sucesso.
     * @throws UsuarioException Caso o usuário não exista ou email já esteja em uso.
     */
    bool editarUsuario(int id, const std::string& novoNome, const std::string& novoEmail);

    /**
     * @brief Busca um usuário pelo ID público.
     *
     * @param id ID do usuário.
     * @return Usuario* Ponteiro para o usuário encontrado.
     * @throws UsuarioException Caso o usuário não exista.
     */
    Usuario* buscarUsuarioPorId(int id) const;

    /**
     * @brief Busca usuários cujo nome contenha a substring fornecida.
     *
     * @param nome Parte do nome procurado.
     * @return std::vector<Usuario*> Vetor com usuários correspondentes.
     * @throws UsuarioException Se não encontrar nenhum usuário.
     */
    std::vector<Usuario*> buscarUsuariosPorNome(const std::string& nome) const;

    /**
     * @brief Lista todos os usuários cadastrados.
     *
     * @return std::vector<Usuario*> Vetor contendo ponteiros dos usuários.
     * @throws UsuarioException Se não houver usuários cadastrados.
     */
    std::vector<Usuario*> listarUsuarios() const;

    /**
     * @brief Verifica se um email já está registrado.
     *
     * @param email Email a verificar.
     * @return true Se o email existir.
     */
    bool emailExistente(const std::string& email) const;

    /**
     * @brief Verifica se um nome já está registrado.
     *
     * @param nome Nome a verificar.
     * @return true Se o nome existir.
     */
    bool nomeExistente(const std::string& nome) const;

    /**
     * @brief Busca o ID de um usuário pelo nome.
     *
     * @param nome Nome do usuário.
     * @return int ID do usuário ou -1 se não encontrado.
     */
    int buscarIdPorNome(const std::string& nome) const;

    // ----------- Ações do Usuário -----------------

    /**
     * @brief Lista todas as tarefas criadas por um usuário.
     *
     * @param idUsuario ID do usuário.
     * @param tarefas Vetor contendo todas as tarefas do sistema.
     * @return std::vector<Tarefa*> Vetor com tarefas correspondentes.
     * @throws UsuarioException Caso o usuário não tenha tarefas.
     */
    std::vector<Tarefa*> listarTarefasDoUsuario(int idUsuario, const std::vector<Tarefa*>& tarefas) const;

    /**
     * @brief Lista todos os grupos dos quais o usuário faz parte.
     *
     * @param idUsuario ID do usuário.
     * @param grupos Lista de grupos existentes.
     * @return std::vector<Grupo*> Vetor com grupos correspondentes.
     * @throws UsuarioException Caso o usuário não participe de nenhum grupo.
     */
    std::vector<Grupo*> listarGruposDoUsuario(int idUsuario, const std::vector<Grupo*>& grupos) const;

    /**
     * @brief Cria um comentário em uma tarefa específica.
     *
     * @param idAutor ID do usuário que comenta.
     * @param texto Texto do comentário.
     * @param idTarefa ID da tarefa.
     * @param gts Gerenciador de Tarefas.
     * @return bool true se o comentário foi adicionado com sucesso.
     * @throws UsuarioException Caso o autor não exista.
     */
    bool criarComentario(int idAutor, const std::string& texto, int idTarefa, GerenciarTarefas &gts);

    /**
     * @brief Carrega os usuários de um arquivo JSON.
     */
    void carregarUsuarios();

    /**
     * @brief Salva os usuários em um arquivo JSON.
     */
    void salvarUsuarios() const;
};

#endif