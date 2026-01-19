#ifndef USUARIO_HPP
#define USUARIO_HPP

#include <iostream>
#include <string>
#include "json.hpp"
using json = nlohmann::json;

/**
 * @class Usuario
 * @brief Classe responsável por armazenar e gerenciar informações de um usuário.
 *
 * A classe Usuario representa um usuário do sistema, contendo informações básicas
 * como ID, nome e e-mail. O ID é gerado automaticamente a partir de um contador
 * estático que garante unicidade. A classe também oferece suporte a
 * serialização e desserialização em JSON.
 */
class Usuario {
    // ============================
    // Atributos privados
    // ============================

    /**<
     * @brief Identificador único do usuário.
     *
     * O ID é atribuído automaticamente no momento da criação do objeto.
     */
    int _id;

    /**<
     * @brief Contador estático que armazena o próximo ID disponível.
     *
     * Cada novo usuário incrementa este valor.
     */
    static int _prox_id;

    /**< @brief Nome completo do usuário. */
    std::string _nome;

    /**< @brief Endereço de e-mail único do usuário. */
    std::string _email;

public:
    // ============================
    // Construtores
    // ============================

    /**
     * @brief Construtor padrão.
     *
     * Inicializa um usuário com nome e email vazios, e atribui automaticamente
     * um novo ID utilizando o contador estático.
     */
    Usuario();

    /**
     * @brief Construtor parametrizado.
     *
     * Cria um novo usuário com nome e e-mail fornecidos e atribui um ID único.
     *
     * @param nome Nome do usuário.
     * @param email E-mail do usuário.
     */
    Usuario(const std::string& nome, const std::string& email);

    /**
     * @brief Destrutor da classe Usuario.
     *
     * Como esta classe não gerencia recursos dinâmicos diretamente,
     * o destrutor é simples.
     */
    ~Usuario();

    // ============================
    // Getters
    // ============================

    /**
     * @brief Obtém o identificador único do usuário.
     *
     * @return int O ID do usuário.
     */
    int getId() const;

    /**
     * @brief Obtém o nome do usuário.
     *
     * @return const std::string& Referência constante ao nome.
     */
    const std::string& getNome() const;

    /**
     * @brief Obtém o e-mail do usuário.
     *
     * @return const std::string& Referência constante ao e-mail.
     */
    const std::string& getEmail() const;

    // ============================
    // Setters
    // ============================

    /**
     * @brief Altera o nome do usuário.
     *
     * @param nome Novo nome a ser atribuído.
     */
    void setNome(const std::string& nome );

    /**
     * @brief Altera o e-mail do usuário.
     *
     * @param email Novo e-mail a ser atribuído.
     */
    void setEmail(const std::string& email);

    /**
     * @brief Imprime as informações completas do usuário.
     *
     * Inclui ID, nome e e-mail.
     */
    void imprimirInfo() const;

    // ============================
    // Serialização JSON
    // ============================

    /**
     * @brief Converte o usuário para uma representação JSON.
     *
     * @return json Objeto JSON contendo os dados do usuário.
     */
    json toJson() const;

    /**
     * @brief Preenche os atributos do usuário a partir de um objeto JSON.
     *
     * @param j Objeto JSON com os dados necessários.
     */
    void fromJson(const json& j);

    /**
     * @brief Define manualmente o ID do usuário.
     *
     * Útil ao recarregar dados de armazenamento.
     *
     * @param id Novo ID.
     */
    void setId(int id) { _id = id; }

    /**
     * @brief Define o valor do próximo ID disponível.
     *
     * Usado após carregar usuários de um arquivo JSON para garantir que não
     * ocorram IDs duplicados.
     *
     * @param proxId Novo valor do contador estático.
     */
    static void setProxId(int proxId) { _prox_id = proxId; }
};

#endif