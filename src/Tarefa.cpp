#include "../include/Tarefa.hpp"
#include "../include/Comentario.hpp"

/**
 * @file Tarefa.cpp
 * @brief Implementação da classe Tarefa.
 */

/**
 * @brief Inicialização do contador estático de IDs de tarefas.
 */
int Tarefa::_prox_id = 1;

/**
 * @brief Construtor padrão da classe Tarefa.
 *
 * Inicializa os atributos com valores padrão e atribui um ID único.
 */
Tarefa::Tarefa()
    : _id_tarefa(_prox_id++),
      _titulo(""),
      _descricao(""),
      _status(""),
      _data_de_entrega(0),
      _id_usuario_criador(0) {}

/**
 * @brief Construtor parametrizado da classe Tarefa.
 *
 * Cria uma tarefa com título, descrição, status, data de entrega e ID do criador.
 * Valida os parâmetros antes da criação.
 *
 * @param titulo Título da tarefa
 * @param descricao Descrição detalhada
 * @param status Status inicial da tarefa
 * @param data_de_entrega Data de entrega (std::time_t)
 * @param id_criador ID do usuário criador
 *
 * @throws std::invalid_argument Se algum parâmetro for inválido
 */
Tarefa::Tarefa(const std::string titulo, const std::string descricao, 
               const std::string status, std::time_t data_de_entrega, int id_criador)
    : _id_tarefa(_prox_id++),
      _titulo(titulo),
      _descricao(descricao),
      _status(status),
      _data_de_entrega(data_de_entrega),
      _id_usuario_criador(id_criador) 
{
    std::time_t agora = std::time(nullptr);
    if(titulo.empty()) throw std::invalid_argument("O titulo e obrigatorio.");
    if(descricao.empty()) throw std::invalid_argument("A descricao e obrigatoria.");
    if(status.empty()) throw std::invalid_argument("O status e obrigatorio.");
    if(data_de_entrega <= agora) throw std::invalid_argument("A data de entrega deve ser futura.");
    if(id_criador <= 0) throw std::invalid_argument("O id do usuario fornecido nao existe.");
}

/**
 * @brief Obtém o identificador único da tarefa.
 * @return int ID da tarefa
 */
int Tarefa::getId() const { return _id_tarefa; }

/**
 * @brief Obtém o título da tarefa.
 * @return std::string Título da tarefa
 */
std::string Tarefa::getTitulo() const { return _titulo; }

/**
 * @brief Obtém a descrição da tarefa.
 * @return std::string Descrição da tarefa
 */
std::string Tarefa::getDescricao() const { return _descricao; }

/**
 * @brief Obtém o status atual da tarefa.
 * @return std::string Status da tarefa
 */
std::string Tarefa::getStatus() const { return _status; }

/**
 * @brief Obtém a data de entrega da tarefa.
 * @return std::time_t Data de entrega
 */
std::time_t Tarefa::getDataDeEntrega() const { return _data_de_entrega; }

/**
 * @brief Obtém o ID do usuário criador.
 * @return int ID do criador
 */
int Tarefa::getIdCriador() const { return _id_usuario_criador; }

/**
 * @brief Obtém os comentários da tarefa.
 * @return Referência constante para o vetor de Comentario
 */
const std::vector<Comentario>& Tarefa::getComentarios() const { return _comentarios; }

/**
 * @brief Define um novo título para a tarefa.
 * @param novo_titulo Novo título
 */
void Tarefa::setTitulo(const std::string& novo_titulo) { _titulo = novo_titulo; }

/**
 * @brief Define uma nova descrição para a tarefa.
 * @param nova_descricao Nova descrição
 */
void Tarefa::setDescricao(const std::string& nova_descricao) { _descricao = nova_descricao; }

/**
 * @brief Define um novo status para a tarefa.
 * @param novo_status Novo status
 */
void Tarefa::setStatus(const std::string& novo_status) { _status = novo_status; }

/**
 * @brief Define uma nova data de entrega para a tarefa.
 * @param nova_data_de_entrega Nova data de entrega
 */
void Tarefa::setDataDeEntrega(std::time_t nova_data_de_entrega) { _data_de_entrega = nova_data_de_entrega; }

/**
 * @brief Adiciona um comentário à tarefa.
 * @param id_autor ID do usuário autor do comentário
 * @param texto Conteúdo do comentário
 * @param id_tarefa ID da tarefa
 * @return true se o comentário foi adicionado com sucesso
 */
bool Tarefa::adicionarComentario(int id_autor, const std::string& texto, int id_tarefa) {
    Comentario c(id_autor, texto, id_tarefa);
    _comentarios.push_back(c);
    return true;
}

/**
 * @brief Imprime as informações completas da tarefa no console.
 */
void Tarefa::imprimirInfo() const {
    char buffer[20];
    std::tm* tm_info = std::localtime(&_data_de_entrega);
    std::strftime(buffer, sizeof(buffer), "%d/%m/%Y", tm_info);
    std::cout << "Id: " << getId() << "\n"
              << "Titulo: " << getTitulo() << "\n"
              << "Descricao: " << getDescricao() << "\n"
              << "Status: " << getStatus() << "\n"
              << "Data de Entrega: " << buffer << "\n";
}

/**
 * @brief Destrutor da classe Tarefa.
 */
Tarefa::~Tarefa() {}

/**
 * @brief Converte a tarefa para JSON.
 * @return json Objeto JSON contendo os dados da tarefa
 */
json Tarefa::toJson() const {
    json j;
    j["id_tarefa"] = _id_tarefa;
    j["titulo"] = _titulo;
    j["descricao"] = _descricao;
    j["status"] = _status;
    j["data_de_entrega"] = _data_de_entrega;
    j["id_usuario_criador"] = _id_usuario_criador;

    json comentarios_json = json::array();
    for (const auto& comentario : _comentarios) {
        comentarios_json.push_back(comentario.toJson());
    }
    j["comentarios"] = comentarios_json;

    return j;
}

/**
 * @brief Restaura a tarefa a partir de um objeto JSON.
 * @param j Objeto JSON contendo os dados da tarefa
 */
void Tarefa::fromJson(const json& j) {
    _id_tarefa = j.at("id_tarefa").get<int>();
    _titulo = j.at("titulo").get<std::string>();
    _descricao = j.at("descricao").get<std::string>();
    _status = j.at("status").get<std::string>();
    _data_de_entrega = j.at("data_de_entrega").get<std::time_t>();
    _id_usuario_criador = j.at("id_usuario_criador").get<int>();

    int maiorIdComentario = 0;
    for (const auto& item : j.at("comentarios")) {
        Comentario comentario;
        comentario.fromJson(item);
        _comentarios.push_back(comentario);

        if (comentario.getId() > maiorIdComentario) {
            maiorIdComentario = comentario.getId();
        }
    }
    Comentario::setProxId(maiorIdComentario + 1);
}
