#include "../include/GerenciarGrupo.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>

#ifndef TESTING
#define TESTING 0
#endif

/**
 * @brief Adiciona um grupo à lista de grupos do gerenciador.
 * 
 * Verifica se já existe um grupo com o mesmo ID ou nome antes de adicioná-lo.
 * Após a adição, os grupos são automaticamente salvos em arquivo (exceto em modo TESTING).
 *
 * @param grupo Objeto Grupo a ser adicionado.
 * @throws std::logic_error Se já existir um grupo com o mesmo ID ou nome.
 */
void GerenciadorDeGrupo::adicionarGrupo(const Grupo& grupo) {
    for (const auto& g : _grupos) {
        if (g.getId() == grupo.getId()) {
            throw std::logic_error("Já existe um grupo com este ID.");
        }
        if (g.getNome() == grupo.getNome()) {
            throw std::logic_error("Já existe um grupo com este nome.");
        }
    }
    _grupos.push_back(grupo);
    salvarGrupos();
}

/**
 * @brief Remove um grupo da lista com base no seu ID.
 *
 * Utiliza o padrão erase-remove idiom para localizar e remover o grupo.
 * Caso nenhum grupo seja removido, lança erro.
 *
 * @param idGrupo ID do grupo a ser removido.
 * @throws std::logic_error Se nenhum grupo com esse ID for encontrado.
 */
void GerenciadorDeGrupo::removerGrupo(int idGrupo) {
    auto tamanhoAntes = _grupos.size();
    _grupos.erase(
        std::remove_if(_grupos.begin(), _grupos.end(),
        [idGrupo](const Grupo& g) { return g.getId() == idGrupo; }),
        _grupos.end()
    );

    salvarGrupos();
    if (_grupos.size() == tamanhoAntes) {
        throw std::logic_error("Grupo não encontrado para remoção.");
    }
}

/**
 * @brief Busca um grupo pelo ID.
 *
 * @param idGrupo ID do grupo a ser procurado.
 * @return Grupo* Ponteiro para o grupo encontrado, ou nullptr caso não exista.
 */
Grupo* GerenciadorDeGrupo::buscarGrupo(int idGrupo) {
    for (auto& g : _grupos)
        if (g.getId() == idGrupo)
            return &g;
    return nullptr;
}

/**
 * @brief Busca um grupo pelo ID retornando sempre ponteiro não-const.
 *
 * Útil quando é necessário manipular o grupo internamente.
 *
 * @param id ID do grupo.
 * @return Grupo* Ponteiro para o grupo, ou nullptr se não encontrado.
 */
Grupo* GerenciadorDeGrupo::buscarGrupoPorIdInterno(int id) {
    for (Grupo& grupo : _grupos) {
        if (grupo.getId() == id) {
            return &grupo;
        }
    }
    return nullptr;
}

/**
 * @brief Lista todos os grupos no terminal.
 *
 * Imprime o ID e nome de cada grupo cadastrado.
 */
void GerenciadorDeGrupo::listarGrupos() const {
    std::cout << "=== Lista de grupos ===" << std::endl;
    for (const auto& g : _grupos)
        std::cout << "ID: " << g.getId() << " | Nome: " << g.getNome() << std::endl;
}

/**
 * @brief Edita nome e descrição de um grupo existente.
 *
 * @param idGrupo ID do grupo a ser editado.
 * @param novoNome Novo nome do grupo.
 * @param novaDescricao Nova descrição.
 *
 * @throws std::logic_error Se o grupo não existir.
 * @throws std::invalid_argument Se nome ou descrição forem vazios.
 */
void GerenciadorDeGrupo::editarGrupo(int idGrupo, const std::string& novoNome, const std::string& novaDescricao) {
    Grupo* grupo = buscarGrupo(idGrupo);
    if (!grupo) {
        throw std::logic_error("Grupo não encontrado.");
    }
    if (novoNome.empty()) {
        throw std::invalid_argument("O novo nome não pode ser vazio.");
    }
    if (novaDescricao.empty()) {
        throw std::invalid_argument("A nova descrição não pode ser vazia.");
    }

    grupo->setNome(novoNome);
    grupo->setDescricao(novaDescricao);
    salvarGrupos();
}

/**
 * @brief Busca um grupo pelo nome.
 *
 * @param nome Nome do grupo.
 * @return int ID do grupo, ou -1 se não encontrado.
 */
int GerenciadorDeGrupo::buscarIdGrupoPorNome(const std::string& nome) const {
    for (const auto& g : _grupos) {
        if (g.getNome() == nome) {
            return g.getId();
        }
    }
    return -1;
}

/**
 * @brief Retorna a lista completa de grupos.
 *
 * @return const std::vector<Grupo>& Vetor de grupos.
 */
const std::vector<Grupo>& GerenciadorDeGrupo::getGrupos() const {
    return _grupos;
}

/**
 * @brief Destrutor do gerenciador.
 *
 * O vetor de grupos é desalocado automaticamente.
 */
GerenciadorDeGrupo::~GerenciadorDeGrupo() {}

/**
 * @brief Carrega os grupos salvos do arquivo JSON.
 *
 * Caso o arquivo não exista, nada é carregado.
 * Também atualiza o próximo ID global dos grupos.
 */
void GerenciadorDeGrupo::carregarGrupos() {
    std::ifstream arquivo("json/grupos.json");
    if (!arquivo.is_open()) {
        return;
    }
    json j_lista;
    arquivo >> j_lista;

    int maiorId = 0;
    
    for (const auto& item : j_lista) {
        Grupo grupo;
        grupo.fromJson(item);
        _grupos.push_back(grupo);

        if (grupo.getId() > maiorId) {
            maiorId = grupo.getId();
        }
    }
    Grupo::setProxId(maiorId + 1);
    arquivo.close();
}

/**
 * @brief Salva todos os grupos atuais no arquivo JSON.
 *
 * Não escreve nada caso TESTING seja 1.
 */
void GerenciadorDeGrupo::salvarGrupos() const {
    
    #if TESTING
        return;
    #endif

    std::ofstream arquivo("json/grupos.json");
    if (!arquivo.is_open()) {
        return;
    }
    
    json j;

    for (const auto& grupo : _grupos) {
        json j_grupo = grupo.toJson();
        j.push_back(j_grupo);
    }
    arquivo << j.dump(4);
    arquivo.close();
}
