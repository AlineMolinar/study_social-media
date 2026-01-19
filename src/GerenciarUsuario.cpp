#include "../include/GerenciarUsuario.hpp"

#include <iostream>
#include <string>
#include <algorithm>
#include <exception>

#ifndef TESTING
#define TESTING 0
#endif

/**
 * @file GerenciarUsuario.cpp
 * @brief Implementação das funcionalidades da classe GerenciarUsuarios.
 *
 * Este arquivo contém a implementação de métodos responsáveis por:
 * - criar, editar, remover e buscar usuários;
 * - verificar unicidade de e-mail e nome;
 * - listar tarefas e grupos associados;
 * - criar comentários em tarefas;
 * - persistir e carregar usuários via JSON.
 */

/**
 * @brief Destrutor da classe GerenciarUsuarios.
 *
 * Responsável por liberar a memória alocada dinamicamente para
 * todos os objetos Usuario armazenados no vetor `_usuarios`.
 */
GerenciarUsuarios::~GerenciarUsuarios() {
    for (auto* usuario : _usuarios) {
        delete usuario;
    }
    _usuarios.clear();
}

// ============================================================
//                  MÉTODOS RELACIONADOS A USUÁRIOS
// ============================================================

/**
 * @brief Verifica se um e-mail já está cadastrado.
 *
 * Percorre a lista interna de usuários e busca algum cujo e-mail
 * coincida com o fornecido.
 *
 * @param email E-mail a ser verificado.
 * @return true se o e-mail já existir, false caso contrário.
 */
bool GerenciarUsuarios::emailExistente(const std::string& email) const {
    for (auto* usuario : _usuarios) {
        if (usuario->getEmail() == email)
            return true;
    }
    return false;
}

/**
 * @brief Verifica se um nome já está cadastrado.
 *
 * @param nome Nome a ser verificado.
 * @return true se já existir algum usuário com esse nome.
 */
bool GerenciarUsuarios::nomeExistente(const std::string& nome) const {
    for (const auto& u : _usuarios) {
        if (u->getNome() == nome)
            return true;
    }
    return false;
}

/**
 * @brief Cria um novo usuário e o adiciona ao sistema.
 *
 * Verifica se nome e e-mail já existem. Caso não existam,
 * cria o usuário e o insere no vetor interno.
 *
 * Lança exceção se nome ou e-mail já estiverem cadastrados.
 *
 * @param nome Nome do usuário.
 * @param email E-mail do usuário.
 * @return Usuario* Ponteiro para o usuário criado.
 * @throws UsuarioException Caso nome ou e-mail já existam.
 */
Usuario* GerenciarUsuarios::criarUsuario(const std::string& nome, const std::string& email) {

    if (emailExistente(email))
        throw UsuarioException("Email ja cadastrado: " + email);

    if (nomeExistente(nome))
        throw UsuarioException("Nome ja cadastrado: " + nome);

    Usuario* novoUsuario = new Usuario(nome, email);
    _usuarios.push_back(novoUsuario);

    salvarUsuarios();
    return novoUsuario;
}

/**
 * @brief Lista todos os usuários cadastrados.
 *
 * @return std::vector<Usuario*> Vetor contendo todos os usuários.
 * @throws UsuarioException Se não houver usuários cadastrados.
 */
std::vector<Usuario*> GerenciarUsuarios::listarUsuarios() const {

    if (_usuarios.empty())
        throw UsuarioException("Nao existem usuarios cadastrados.");

    return _usuarios;
}

/**
 * @brief Edita o nome e/ou e-mail de um usuário existente.
 *
 * Verifica unicidade do novo e-mail. Caso tudo esteja correto,
 * atualiza os dados do usuário.
 *
 * @param id ID do usuário a ser editado.
 * @param novoNome Novo nome.
 * @param novoEmail Novo e-mail.
 * @return true Se a edição foi bem-sucedida.
 * @throws UsuarioException Se o ID não existir ou o novo e-mail já estiver em uso.
 */
bool GerenciarUsuarios::editarUsuario(int id, const std::string& novoNome, const std::string& novoEmail) {

    Usuario* usuario = buscarUsuarioPorIdInterno(id);
    if (!usuario)
        throw UsuarioException("Usuario com ID " + std::to_string(id) + " nao encontrado.");

    if (usuario->getEmail() != novoEmail && emailExistente(novoEmail))
        throw UsuarioException("O email '" + novoEmail + "' ja esta sendo usado por outro usuario.");

    usuario->setNome(novoNome);
    usuario->setEmail(novoEmail);

    salvarUsuarios();
    return true;
}

/**
 * @brief Remove um usuário do sistema.
 *
 * Busca o usuário pelo ID, remove-o do vetor e desaloca sua memória.
 *
 * @param id ID do usuário.
 * @return true Se o usuário foi removido.
 * @throws UsuarioException Se o usuário não for encontrado.
 */
bool GerenciarUsuarios::removerUsuario(int id) {

    for (auto it = _usuarios.begin(); it != _usuarios.end(); ++it) {
        if ((*it)->getId() == id) {

            delete *it;
            _usuarios.erase(it);

            salvarUsuarios();
            return true;
        }
    }

    throw UsuarioException("Nao foi possivel remover. Usuario com ID "
                           + std::to_string(id) + " nao encontrado.");
}

/**
 * @brief Busca um usuário pelo ID.
 *
 * @param id ID do usuário.
 * @return Usuario* Ponteiro para o usuário encontrado.
 * @throws UsuarioException Caso o usuário não exista.
 */
Usuario* GerenciarUsuarios::buscarUsuarioPorId(int id) const {
    Usuario* usuario = buscarUsuarioPorIdInterno(id);

    if (!usuario)
        throw UsuarioException("Usuario com ID " + std::to_string(id) + " nao encontrado.");

    return usuario;
}

/**
 * @brief Busca o ID de um usuário pelo nome.
 *
 * @param nome Nome do usuário.
 * @return int O ID correspondente, ou -1 se não encontrado.
 */
int GerenciarUsuarios::buscarIdPorNome(const std::string& nome) const {
    for (const auto& usuario : _usuarios) {
        if (usuario->getNome() == nome)
            return usuario->getId();
    }
    return -1;
}

/**
 * @brief Busca interna (privada) por um usuário pelo ID.
 *
 * @param id ID do usuário.
 * @return Usuario* Ponteiro para o usuário ou nullptr se não encontrado.
 */
Usuario* GerenciarUsuarios::buscarUsuarioPorIdInterno(int id) const {
    for (auto* usuario : _usuarios) {
        if (usuario->getId() == id)
            return usuario;
    }
    return nullptr;
}

/**
 * @brief Busca usuários com nome parcial ou completo igual ao parâmetro.
 *
 * @param nome Trecho ou nome completo buscado.
 * @return std::vector<Usuario*> Vetor contendo os usuários encontrados.
 * @throws UsuarioException Se nenhum usuário corresponder ao nome.
 */
std::vector<Usuario*> GerenciarUsuarios::buscarUsuariosPorNome(const std::string& nome) const {

    std::vector<Usuario*> encontrados;

    for (auto* usuario : _usuarios) {
        if (usuario->getNome().find(nome) != std::string::npos)
            encontrados.push_back(usuario);
    }

    if (encontrados.empty())
        throw UsuarioException("Nenhum usuario encontrado contendo: " + nome);

    return encontrados;
}

// ============================================================
//            RELACIONAMENTO ENTRE USUÁRIOS E AÇÕES
// ============================================================

/**
 * @brief Lista as tarefas criadas por um usuário.
 *
 * @param idUsuario ID do usuário.
 * @param tarefas Lista completa de tarefas.
 * @return std::vector<Tarefa*> Vetor com as tarefas do usuário.
 * @throws UsuarioException Caso o usuário não tenha tarefas.
 */
std::vector<Tarefa*> GerenciarUsuarios::listarTarefasDoUsuario(
    int idUsuario,
    const std::vector<Tarefa*>& tarefas
) const {

    std::vector<Tarefa*> resultado;

    for (auto* tarefa : tarefas) {
        if (tarefa->getIdCriador() == idUsuario)
            resultado.push_back(tarefa);
    }

    if (resultado.empty())
        throw UsuarioException("O usuario " + std::to_string(idUsuario) +
                               " nao possui tarefas cadastradas.");

    return resultado;
}

/**
 * @brief Lista os grupos dos quais o usuário participa.
 *
 * @param idUsuario ID do usuário.
 * @param grupos Vetor contendo todos os grupos disponíveis.
 * @return std::vector<Grupo*> Vetor com grupos do usuário.
 * @throws UsuarioException Caso o usuário não esteja em nenhum grupo.
 */
std::vector<Grupo*> GerenciarUsuarios::listarGruposDoUsuario(
    int idUsuario,
    const std::vector<Grupo*>& grupos
) const {

    std::vector<Grupo*> resultado;

    for (auto* grupo : grupos) {
        if (grupo->buscarMembro(idUsuario))
            resultado.push_back(grupo);
    }

    if (resultado.empty())
        throw UsuarioException("O usuario " + std::to_string(idUsuario) +
                               " nao pertence a nenhum grupo.");

    return resultado;
}

/**
 * @brief Cria um comentário em uma tarefa, feito por um usuário.
 *
 * @param idAutor ID do autor.
 * @param texto Texto do comentário.
 * @param idTarefa ID da tarefa.
 * @param gt Referência ao gerenciador de tarefas.
 * @return true Se o comentário foi criado.
 * @throws UsuarioException Se o autor não existir.
 */
bool GerenciarUsuarios::criarComentario(
    int idAutor,
    const std::string& texto,
    int idTarefa,
    GerenciarTarefas& gt
) {
    Usuario* autor = buscarUsuarioPorIdInterno(idAutor);

    if (!autor)
        throw UsuarioException("Usuario com ID " + std::to_string(idAutor) +
                               " nao encontrado. Nao foi possivel criar comentario.");

    gt.adicionarComentario(idAutor, texto, idTarefa);
    return true;
}

// ============================================================
//                     PERSISTÊNCIA EM JSON
// ============================================================

/**
 * @brief Salva os usuários em arquivo JSON.
 *
 * O arquivo é salvo em `json/usuarios.json`.
 * Este método é desativado em testes (`TESTING` definido como 1).
 */
void GerenciarUsuarios::salvarUsuarios() const {

    #if TESTING
        return;
    #endif

    std::ofstream arquivo("json/usuarios.json");
    if (!arquivo.is_open()) {
        return;
    }

    json j_lista = json::array();
    for (const auto* u : _usuarios) {
        j_lista.push_back(u->toJson());
    }

    arquivo << j_lista.dump(4);
    arquivo.close();
}

/**
 * @brief Carrega usuários do arquivo JSON.
 *
 * Lê o arquivo `json/usuarios.json`, recria todos os objetos Usuario
 * e redefine o próximo ID disponível.
 */
void GerenciarUsuarios::carregarUsuarios() {
    std::ifstream arquivo("json/usuarios.json");
    if (!arquivo.is_open()) {
        return;
    }

    json j_lista;
    arquivo >> j_lista;

    int maiorId = 0;
    for (const auto& item : j_lista) {
        Usuario* u = new Usuario();
        u->fromJson(item);
        _usuarios.push_back(u);

        if (u->getId() > maiorId)
            maiorId = u->getId();
    }

    Usuario::setProxId(maiorId + 1);
    arquivo.close();
}
