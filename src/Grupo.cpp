#include "../include/Grupo.hpp"
#include <iostream>
#include <algorithm>

#include "../include/GerenciarUsuario.hpp"
#include "../include/GerenciarTarefa.hpp"

int Grupo::_prox_id = 1;

// --- Construtores ---

/**
 * @brief Construtor da classe Grupo.
 *
 * Inicializa um novo Grupo com nome e descrição fornecidos.
 * O ID é atribuído automaticamente usando o contador interno _prox_id.
 *
 * @param nome Nome do grupo.
 * @param descricao Descrição do grupo.
 *
 * @throws std::invalid_argument Caso o nome ou descrição sejam vazios.
 */
Grupo::Grupo(const std::string& nome, const std::string& descricao)
    : _id(_prox_id++)
{
    if (nome.empty()) {
        throw std::invalid_argument("Nome do grupo não pode ser vazio.");
    }
    if (descricao.empty()) {
        throw std::invalid_argument("Descrição do grupo não pode ser vazia.");
    }

    _nome = nome;
    _descricao = descricao;
}

/**
 * @brief Construtor padrão da classe Grupo.
 *
 * Cria um grupo vazio com ID automático, nome e descrição vazios,
 * e vetores de membros e tarefas também vazios.
 */
Grupo::Grupo()
    : _id(_prox_id++), _nome(""), _descricao(""), _membros(), _tarefas() {}


// --- Getters ---

/**
 * @brief Retorna o ID do grupo.
 * @return int ID único do grupo.
 */
int Grupo::getId() const { return _id; }

/**
 * @brief Retorna o nome do grupo.
 * @return std::string Nome do grupo.
 */
std::string Grupo::getNome() const { return _nome; }

/**
 * @brief Retorna a descrição do grupo.
 * @return std::string Descrição do grupo.
 */
std::string Grupo::getDescricao() const { return _descricao; }

/**
 * @brief Retorna os IDs dos membros do grupo.
 * @return std::vector<int> Vetor contendo IDs dos membros.
 */
std::vector<int> Grupo::getMembros() const { return _membros; }

/**
 * @brief Retorna os IDs das tarefas associadas ao grupo.
 * @return std::vector<int> Vetor contendo IDs das tarefas.
 */
std::vector<int> Grupo::getTarefas() const { return _tarefas; }


// --- Setters ---

/**
 * @brief Define um novo nome para o grupo.
 * @param novoNome Nome atualizado a ser atribuído.
 */
void Grupo::setNome(const std::string& novoNome) { _nome = novoNome; }

/**
 * @brief Define uma nova descrição para o grupo.
 * @param novaDescricao Texto da nova descrição.
 */
void Grupo::setDescricao(const std::string& novaDescricao) { _descricao = novaDescricao; }


// --- Membros ---

/**
 * @brief Adiciona um membro ao grupo.
 *
 * @param idUsuario ID do usuário a ser incluído.
 *
 * @throws std::invalid_argument Caso o ID seja inválido (<= 0).
 * @throws std::logic_error Caso o usuário já seja membro.
 */
void Grupo::adicionarMembro(int idUsuario) {
    if (idUsuario <= 0) {
        throw std::invalid_argument("ID de usuário inválido.");
    }
    if (buscarMembro(idUsuario)) {
        throw std::logic_error("Usuário já é membro do grupo.");
    }
    _membros.push_back(idUsuario);
}

/**
 * @brief Remove um membro do grupo pelo ID.
 *
 * A remoção utiliza o padrão erase-remove.
 *
 * @param idUsuario ID do usuário a remover.
 *
 * @throws std::logic_error Caso o usuário não esteja no grupo.
 */
void Grupo::removerMembro(int idUsuario) {
    if (!buscarMembro(idUsuario)) {
        throw std::logic_error("Usuário não está no grupo.");
    }
    _membros.erase(std::remove(_membros.begin(), _membros.end(), idUsuario), _membros.end());
}

/**
 * @brief Verifica se um ID corresponde a um membro do grupo.
 *
 * @param idUsuario ID do usuário a verificar.
 * @return true Se o usuário estiver no grupo.
 * @return false Caso contrário.
 */
bool Grupo::buscarMembro(int idUsuario) const {
    return std::find(_membros.begin(), _membros.end(), idUsuario) != _membros.end();
}

/**
 * @brief Exibe no console os membros do grupo, mostrando seus nomes.
 *
 * @param gerUsuarios Ponteiro para o gerenciador de usuários
 * responsável por buscar os nomes dos membros.
 */
void Grupo::listarMembros(const GerenciarUsuarios* gerUsuarios) const {
    std::cout << "Membros do grupo " << _nome << ":\n";
    for (int id : _membros){
        Usuario* u = gerUsuarios->buscarUsuarioPorIdInterno(id);
        std::cout << " - " << u->getNome() << std::endl;
    }
}

/**
 * @brief Substitui um ID de membro por outro.
 *
 * @param idAntigo ID atual.
 * @param idNovo Novo ID a ser inserido.
 */
void Grupo::editarMembro(int idAntigo, int idNovo) {
    for (int& id : _membros)
        if (id == idAntigo) id = idNovo;
}


// --- Tarefas ---

/**
 * @brief Adiciona uma tarefa ao grupo.
 *
 * @param idTarefa ID da tarefa.
 *
 * @throws std::invalid_argument Se o ID for inválido.
 * @throws std::logic_error Se a tarefa já estiver associada ao grupo.
 */
void Grupo::adicionarTarefa(int idTarefa) {
    if (idTarefa <= 0) {
        throw std::invalid_argument("ID de tarefa inválido.");
    }
    if (buscarTarefa(idTarefa)) {
        throw std::logic_error("Tarefa já existe no grupo.");
    }
    _tarefas.push_back(idTarefa);
}

/**
 * @brief Remove uma tarefa pelo ID.
 *
 * Utiliza erase-remove.
 *
 * @param idTarefa ID da tarefa a remover.
 */
void Grupo::removerTarefa(int idTarefa) {
    _tarefas.erase(std::remove(_tarefas.begin(), _tarefas.end(), idTarefa), _tarefas.end());
}

/**
 * @brief Verifica se um ID corresponde a uma tarefa associada ao grupo.
 *
 * @param idTarefa ID da tarefa.
 * @return true Se existir no grupo.
 * @return false Caso contrário.
 */
bool Grupo::buscarTarefa(int idTarefa) const {
    return std::find(_tarefas.begin(), _tarefas.end(), idTarefa) != _tarefas.end();
}

/**
 * @brief Lista todas as tarefas associadas ao grupo.
 *
 * @param gerTarefas Ponteiro para o gerenciador de tarefas
 * utilizado para obter os títulos das tarefas.
 */
void Grupo::listarTarefas(GerenciarTarefas* gerTarefas) const {
    std::cout << "Tarefas do grupo " << _nome << ":\n";

    for (int id : _tarefas) {
        Tarefa* t = gerTarefas->buscarTarefa(id);
        if (t)
            std::cout << " - " << t->getTitulo() << std::endl;
        else
            std::cout << " - [Tarefa com ID " << id << " nao encontrada]\n";
    }
}

/**
 * @brief Substitui um ID de tarefa por outro.
 *
 * @param idAntigo ID atual.
 * @param idNovo Novo ID a ser aplicado.
 */
void Grupo::editarTarefa(int idAntigo, int idNovo) {
    for (int& id : _tarefas)
        if (id == idAntigo) id = idNovo;
}


// --- Destrutor ---

/**
 * @brief Destrutor da classe Grupo.
 *
 * Nenhuma desalocação é necessária, pois apenas IDs inteiros são armazenados.
 */
Grupo::~Grupo() {}


// --- Métodos de JSON ---

/**
 * @brief Carrega os dados do grupo a partir de um objeto JSON.
 *
 * @param j Objeto JSON contendo id, nome, membros e tarefas.
 */
void Grupo::fromJson(const json& j) {
    _id = j.at("id_grupo").get<int>();
    _nome = j.at("nome").get<std::string>();
    _membros = j.at("membros").get<std::vector<int>>();
    _tarefas = j.at("tarefas").get<std::vector<int>>();
}

/**
 * @brief Converte os dados do grupo para JSON.
 *
 * @return json Estrutura JSON contendo todos os atributos do grupo.
 */
json Grupo::toJson() const {
    json j;
    j["id_grupo"] = _id;
    j["nome"] = _nome;
    j["membros"] = _membros;
    j["tarefas"] = _tarefas;
    return j;
}
