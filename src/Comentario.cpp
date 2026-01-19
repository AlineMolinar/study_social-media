/**
 * @file Comentario.cpp
 * @brief Implementação da classe Comentario, responsável por representar e manipular comentários associados a tarefas.
 */

#include "../include/Comentario.hpp"

int Comentario::_prox_id = 1;

/**
 * @brief Construtor da classe Comentario.
 *
 * Inicializa um novo comentário com os parâmetros fornecidos e registra a data/hora atual.
 *
 * @param idAutor Identificador do autor do comentário.
 * @param texto Conteúdo textual do comentário.
 * @param idTarefa Identificador da tarefa à qual o comentário está associado.
 *
 * @throws std::invalid_argument Se algum parâmetro for inválido.
 */
Comentario::Comentario(int idAutor, const std::string& texto, int idTarefa)
    : _id(_prox_id++), _ativo(true)
{
    if (idAutor <= 0) {
        throw std::invalid_argument("ID do autor inválido.");
    }
    if (texto.empty() || texto.find_first_not_of(' ') == std::string::npos) {
        throw std::invalid_argument("Texto do comentário não pode ser vazio.");
    }
    if (idTarefa <= 0) {
        throw std::invalid_argument("ID da tarefa inválido.");
    }

    _idAutor = idAutor;
    _texto = texto;
    _idTarefa = idTarefa;
    _dataHora = std::time(nullptr);
}

/**
 * @brief Construtor padrão da classe Comentario.
 *
 * Cria um comentário vazio e inativo até ser preenchido.
 */
Comentario::Comentario()
    : _id(_prox_id++), _idAutor(0), _texto(""), _dataHora(0), _idTarefa(0), _ativo(true) {}


// ======================================================
// Getters
// ======================================================

/**
 * @brief Retorna o identificador único do comentário.
 * @return int ID do comentário.
 */
int Comentario::getId() const { return _id; }

/**
 * @brief Retorna o identificador do autor do comentário.
 * @return int ID do autor.
 */
int Comentario::getIdAutor() const { return _idAutor; }

/**
 * @brief Retorna o texto do comentário.
 * @return std::string Conteúdo textual do comentário.
 */
std::string Comentario::getTexto() const { return _texto; }

/**
 * @brief Retorna a data e hora em que o comentário foi criado.
 * @return std::time_t Data/hora de criação.
 */
std::time_t Comentario::getDataHora() const { return _dataHora; }

/**
 * @brief Retorna o identificador da tarefa associada ao comentário.
 * @return int ID da tarefa.
 */
int Comentario::getIdTarefa() const { return _idTarefa; }

/**
 * @brief Indica se o comentário ainda está ativo (não deletado).
 * @return true se o comentário está ativo, false caso contrário.
 */
bool Comentario::estaAtivo() const { return _ativo; }


// ======================================================
// Setters
// ======================================================

/**
 * @brief Atualiza o texto do comentário, se ele ainda estiver ativo.
 *
 * @param novoTexto Novo conteúdo textual do comentário.
 *
 * @throws std::logic_error Se o comentário estiver deletado.
 * @throws std::invalid_argument Se o novo texto for vazio.
 */
void Comentario::setTexto(const std::string& novoTexto) {
    if (!_ativo) {
        throw std::logic_error("Comentário deletado não pode ser editado.");
    }
    if (novoTexto.empty()) {
        throw std::invalid_argument("O novo texto não pode ser vazio.");
    }
    _texto = novoTexto;
}

/**
 * @brief Define um novo autor para o comentário.
 * @param novoIdAutor ID do novo autor.
 */
void Comentario::setIdAutor(int novoIdAutor) { _idAutor = novoIdAutor; }

/**
 * @brief Define uma nova tarefa associada ao comentário.
 * @param novoIdTarefa ID da nova tarefa.
 */
void Comentario::setIdTarefa(int novoIdTarefa) { _idTarefa = novoIdTarefa; }


// ======================================================
// Métodos principais
// ======================================================

/**
 * @brief Exibe as informações do comentário no terminal.
 *
 * Mostra o autor, a tarefa, a data/hora e o texto do comentário.
 * Se o comentário tiver sido deletado, exibe uma mensagem indicando isso.
 */
void Comentario::exibir() const {
    if (_ativo) {
        char buffer[80];
        std::tm* timeinfo = std::localtime(&_dataHora);
        std::strftime(buffer, 80, "%d/%m/%Y %H:%M", timeinfo);

        std::cout << "Autor (ID): " << _idAutor << std::endl;
        std::cout << "Tarefa (ID): " << _idTarefa << std::endl;
        std::cout << "Data: " << buffer << std::endl;
        std::cout << "Comentario: " << _texto << std::endl;
    } else {
        std::cout << "[Comentário deletado]" << std::endl;
    }
}

/**
 * @brief Edita o conteúdo do comentário, se ele ainda estiver ativo.
 *
 * @param novoTexto Novo texto substituto.
 */
void Comentario::editar(const std::string& novoTexto) {
    if (_ativo) {
        _texto = novoTexto;
    } else {
        std::cout << "Erro: não é possível editar um comentário deletado." << std::endl;
    }
}

/**
 * @brief Marca o comentário como deletado.
 *
 * O campo `_ativo` é definido como `false` e o texto é substituído
 * por uma mensagem padrão indicando remoção.
 */
void Comentario::deletar() {
    _ativo = false;
    _texto = "[Comentário removido]";
}

/**
 * @brief Destrutor da classe Comentario.
 */
Comentario::~Comentario() {}


// ======================================================
// Serialização JSON
// ======================================================

/**
 * @brief Converte o comentário para uma estrutura JSON.
 * @return json Objeto JSON contendo os dados do comentário.
 */
json Comentario::toJson() const {
    json j;
    j["id"] = _id;
    j["idAutor"] = _idAutor;
    j["texto"] = _texto;
    j["dataHora"] = _dataHora;
    j["idTarefa"] = _idTarefa;
    j["ativo"] = _ativo;
    return j;
}

/**
 * @brief Carrega os dados de um comentário a partir de um JSON.
 *
 * @param j Objeto JSON contendo os dados.
 */
void Comentario::fromJson(const json& j) {
    _id = j.at("id").get<int>();
    _idAutor = j.at("idAutor").get<int>();
    _texto = j.at("texto").get<std::string>();
    _dataHora = j.at("dataHora").get<std::time_t>();
    _idTarefa = j.at("idTarefa").get<int>();
    _ativo = j.at("ativo").get<bool>();
}
