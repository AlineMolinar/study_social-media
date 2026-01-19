#include "../include/GerenciarTarefa.hpp"
#include "../include/Comentario.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "json.hpp"

using json = nlohmann::json;

#ifndef TESTING
#define TESTING 0
#endif

// ============================
// Construtores e Destrutor
// ============================

/**
 * @brief Construtor padrão.
 *
 * Inicializa a lista de tarefas vazia.
 */
GerenciarTarefas::GerenciarTarefas() {}

/**
 * @brief Destrutor da classe.
 */
GerenciarTarefas::~GerenciarTarefas() {}

// ============================
// Métodos principais
// ============================

/**
 * @brief Busca o ID de uma tarefa pelo título.
 * @param titulo Título da tarefa
 * @return int ID da tarefa
 * @throws TarefaException Se não encontrar a tarefa
 */
int GerenciarTarefas::buscarIdTarefaPorTitulo(std::string titulo) {
    for(auto &t : _tarefas){
        if(t.getTitulo() == titulo) return t.getId();
    }
    throw TarefaException("Tarefa inexistente");
}

/**
 * @brief Busca uma tarefa pelo ID.
 * @param id_tarefa ID da tarefa
 * @return Ponteiro para a tarefa encontrada, ou nullptr se não encontrada
 */
Tarefa* GerenciarTarefas::buscarTarefa(int id_tarefa) {
    for(auto &t : _tarefas){
        if(t.getId() == id_tarefa) return &t;
    }
    return nullptr;
}

/**
 * @brief Adiciona uma nova tarefa.
 * @param titulo Título da tarefa
 * @param descricao Descrição detalhada
 * @param status Status inicial
 * @param data_de_entrega Data de entrega
 * @param id_criador ID do usuário criador
 * @throws TarefaException se o título já existir
 * @throws std::invalid_argument se algum parâmetro for inválido
 */
void GerenciarTarefas::adicionarTarefa(const std::string titulo, const std::string descricao, 
                                       const std::string status, std::time_t data_de_entrega, int id_criador) {
    for(auto &t : _tarefas){
        if(t.getTitulo() == titulo) throw TarefaException("Titulo duplicado");
    }
    if(id_criador <= 0) throw std::invalid_argument("ID inválido");
    if(titulo.empty()) throw std::invalid_argument("Título vazio");
    if(descricao.empty()) throw std::invalid_argument("Descrição vazia");
    if(status.empty()) throw std::invalid_argument("Status vazio");

    std::time_t agora = std::time(nullptr);
    if(data_de_entrega <= agora) throw std::invalid_argument("Data de entrega deve ser futura");

    Tarefa nova_tarefa(titulo, descricao, status, data_de_entrega, id_criador);
    _tarefas.push_back(nova_tarefa);
    salvarTarefas();
}

/**
 * @brief Edita uma tarefa existente.
 * @param id_tarefa ID da tarefa a ser editada
 * @param novo_titulo Novo título
 * @param nova_descricao Nova descrição
 * @param novo_status Novo status
 * @param nova_data_de_entrega Nova data de entrega
 * @return true se a edição foi bem-sucedida
 * @throws TarefaException Se o ID não existir ou título duplicado
 * @throws std::invalid_argument Se algum parâmetro for inválido
 */
bool GerenciarTarefas::editarTarefa(int id_tarefa, const std::string novo_titulo, const std::string nova_descricao,
                                    const std::string novo_status, std::time_t nova_data_de_entrega) {

    Tarefa* tarefa_editada = buscarTarefa(id_tarefa);
    if(!tarefa_editada) throw TarefaException("ID inexistente");

    for(auto &t : _tarefas){
        if(t.getTitulo() == novo_titulo && t.getId() != id_tarefa){
            throw TarefaException("Titulo duplicado");
        }
    }

    if(novo_titulo.empty()) throw std::invalid_argument("Título vazio");
    if(nova_descricao.empty()) throw std::invalid_argument("Descrição vazia");
    if(novo_status.empty()) throw std::invalid_argument("Status vazio");

    std::time_t agora = std::time(nullptr);
    if(nova_data_de_entrega <= agora) throw std::invalid_argument("Data de entrega deve ser futura");

    tarefa_editada->setTitulo(novo_titulo);
    tarefa_editada->setDescricao(nova_descricao);
    tarefa_editada->setStatus(novo_status);
    tarefa_editada->setDataDeEntrega(nova_data_de_entrega);

    salvarTarefas();
    return true;
}

/**
 * @brief Exclui uma tarefa pelo ID.
 * @param id_tarefa ID da tarefa
 * @return true se a tarefa foi excluída
 * @throws TarefaException Se o ID não existir
 */
bool GerenciarTarefas::excluirTarefa(int id_tarefa) {
    for(auto it = _tarefas.begin(); it != _tarefas.end(); ++it){
        if(it->getId() == id_tarefa){
            _tarefas.erase(it);
            salvarTarefas();
            return true;
        }
    }
    throw TarefaException("ID inválido");
}

/**
 * @brief Lista todas as tarefas cadastradas.
 */
void GerenciarTarefas::listarTarefas() const {
    if(_tarefas.empty()){
        std::cout << "O sistema ainda não possui tarefas" << std::endl;
        return;
    }
    std::cout << "LISTA DE TAREFAS" << std::endl;
    for(const auto &t : _tarefas){
        t.imprimirInfo();
    }
}

/**
 * @brief Retorna todas as tarefas.
 * @return Vetor com todas as tarefas
 */
const std::vector<Tarefa> GerenciarTarefas::getTarefas() const {
    return _tarefas;
}

/**
 * @brief Adiciona um comentário a uma tarefa.
 * @param id_autor ID do usuário autor
 * @param texto Conteúdo do comentário
 * @param id_tarefa ID da tarefa
 * @return true se o comentário foi adicionado
 * @throws std::invalid_argument Se parâmetros forem inválidos
 */
bool GerenciarTarefas::adicionarComentario(int id_autor, const std::string &texto, int id_tarefa) {
    Tarefa* t = buscarTarefa(id_tarefa);
    if(!t) throw std::invalid_argument("ID inválido");
    if(id_autor <= 0) throw std::invalid_argument("ID inválido");
    if(texto.empty()) throw std::invalid_argument("Texto vazio");

    t->adicionarComentario(id_autor, texto, id_tarefa);
    salvarTarefas();
    return true;
}

/**
 * @brief Lista todos os comentários de uma tarefa.
 * @param id_tarefa ID da tarefa
 */
void GerenciarTarefas::listarComentarios(int id_tarefa){
    Tarefa* t = buscarTarefa(id_tarefa);
    if(!t) return;
    for(const auto &c : t->getComentarios()){
        c.exibir();
    }
}

// ============================
// Serialização JSON
// ============================

/**
 * @brief Salva todas as tarefas em arquivo JSON.
 */
void GerenciarTarefas::salvarTarefas() const {
    #if TESTING
        return;
    #endif

    std::ofstream arquivo("json/tarefas.json");
    if(!arquivo.is_open()) return;

    json j;
    for(const auto &t : _tarefas){
        j.push_back(t.toJson());
    }
    arquivo << j.dump(4);
    arquivo.close();
}

/**
 * @brief Carrega tarefas a partir de um arquivo JSON.
 */
void GerenciarTarefas::carregarTarefas(){
    std::ifstream arquivo("json/tarefas.json");
    if(!arquivo.is_open()) return;

    json j;
    arquivo >> j;

    int maiorIdTarefa = 0;
    for(const auto &item : j){
        Tarefa t;
        t.fromJson(item);
        _tarefas.push_back(t);
        if(t.getId() > maiorIdTarefa) maiorIdTarefa = t.getId();
    }
    Tarefa::setProxId(maiorIdTarefa + 1);
    arquivo.close();
}
