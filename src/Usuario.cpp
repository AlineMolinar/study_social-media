#include "../include/Usuario.hpp"

#include <iostream>
#include <string>

/**
 * @brief Variável estática que armazena o próximo ID disponível para um novo usuário.
 *
 * Garante que cada nova instância de Usuario tenha um ID único e sequencial.
 */
int Usuario::_prox_id = 1;

// ====================== CONSTRUTORES ======================

/**
 * @brief Construtor padrão da classe Usuario.
 *
 * Cria um objeto Usuario com nome e e-mail vazios e ID igual a 0.
 * Este construtor é usado principalmente durante carregamentos externos
 * (como leitura de arquivo JSON), onde os valores serão definidos manualmente depois.
 */
Usuario::Usuario() {
    _nome = "";
    _email = "";
    _id = 0;
}

/**
 * @brief Construtor parametrizado da classe Usuario.
 *
 * Cria um usuário com nome e e-mail fornecidos e define um ID único automaticamente.
 * Também realiza validações básicas nos parâmetros.
 *
 * @param nome Nome do usuário (não pode ser vazio).
 * @param email E-mail do usuário (não pode ser vazio e deve conter '@').
 *
 * @throws std::invalid_argument Se nome ou e-mail forem inválidos.
 */
Usuario::Usuario(const std::string& nome, const std::string& email) {

    if (nome.empty()) {
        throw std::invalid_argument("Nome nao pode ser vazio.");
    }
    if (email.empty()) {
        throw std::invalid_argument("Email nao pode ser vazio.");
    }
    if (email.find('@') == std::string::npos) {
        throw std::invalid_argument("Email invalido (faltando @).");
    }

    _nome = nome;
    _email = email;
    _id = _prox_id++;
}

// ====================== GETTERS ======================

/**
 * @brief Obtém o ID único do usuário.
 *
 * @return int O ID do usuário.
 */
int Usuario::getId() const {
    return _id;
}

/**
 * @brief Obtém o nome do usuário.
 *
 * @return const std::string& Referência constante para o nome.
 */
const std::string& Usuario::getNome() const {
    return _nome;
}

/**
 * @brief Obtém o e-mail do usuário.
 *
 * @return const std::string& Referência constante para o e-mail.
 */
const std::string& Usuario::getEmail() const {
    return _email;
}

// ====================== SETTERS ======================

/**
 * @brief Define um novo nome para o usuário.
 *
 * @param nome Novo nome (não pode ser vazio).
 * @throws std::invalid_argument Se o nome for vazio.
 */
void Usuario::setNome(const std::string& nome) {

    if (nome.empty()) {
        throw std::invalid_argument("Nome nao pode ser vazio.");
    }

    _nome = nome;
}

/**
 * @brief Define um novo e-mail para o usuário.
 *
 * @param email Novo e-mail (não pode ser vazio e deve conter '@').
 * @throws std::invalid_argument Se o e-mail for inválido.
 */
void Usuario::setEmail(const std::string& email) {

    if (email.empty()) {
        throw std::invalid_argument("Email nao pode ser vazio.");
    }

    if (email.find('@') == std::string::npos) {
        throw std::invalid_argument("Email invalido (faltando @).");
    }

    _email = email;
}

// ====================== OUTROS MÉTODOS ======================

/**
 * @brief Imprime no console as informações básicas do usuário.
 *
 * Formato:
 *  Id: X, nome: Y, email: Z
 */
void Usuario::imprimirInfo() const {
    std::cout << "Id: " << _id
              << ", nome: " << _nome
              << ", email: " << _email
              << std::endl;
}

/**
 * @brief Destrutor padrão da classe Usuario.
 *
 * Não realiza operações adicionais, pois os atributos são gerenciados automaticamente.
 */
Usuario::~Usuario() {}

/**
 * @brief Carrega os dados do usuário a partir de um objeto JSON.
 *
 * Espera um JSON no formato:
 * {
 *   "id": 1,
 *   "nome": "Exemplo",
 *   "email": "exemplo@mail.com"
 * }
 *
 * @param j Objeto JSON contendo os dados do usuário.
 */
void Usuario::fromJson(const json& j) {
    _id = j.at("id").get<int>();
    _nome = j.at("nome").get<std::string>();
    _email = j.at("email").get<std::string>();
}

/**
 * @brief Serializa o objeto Usuario em um JSON.
 *
 * @return json Objeto contendo os dados do usuário.
 */
json Usuario::toJson() const {
    json j;
    j["id"] = _id;
    j["nome"] = _nome;
    j["email"] = _email;
    return j;
}