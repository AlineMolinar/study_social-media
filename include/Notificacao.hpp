#ifndef NOTIFICACAO_HPP
#define NOTIFICACAO_HPP

#include <string>
#include <iostream>
#include <ctime>

#include "Usuario.hpp"
#include "Tarefa.hpp"
#include "Grupo.hpp"
#include "Comentario.hpp"

/**
 * @class Fonte
 * @brief Representa uma base para a origem poder ser acessada pelas notificações, 
   independente de ser tarefa, comentário ou etc.
 * 
 * Permite destruição polimórfica.
 */
class FonteBase {
    public:
    /**
         * @brief Destrutor polimórfico
         *
         */
        virtual ~FonteBase() = default;

        /**
         * @brief Retorna o Id do dono da fonte
         *
         * @return Id do usuário dono do objeto que causou a notificação
         */
        virtual int getIdAutor() const = 0;

        /**
         * @brief Exibe um texto que indica a fonte da notificação
         *
         * @return Texto da notificação com base na fonte
         */
        virtual std::string getDados() const = 0; 

        /**
         * @brief Tipifica o wrapper com base em sua fonte
         *
         * @return Indicador de tipo do wrapper
         */
        virtual char getTipo() const = 0;

        /**
         * @brief Acessa o Id de sua fonte
         *
         * @return Id da fonte
         */
        virtual int getIdFonte() const = 0;
};

/**
 * @class TarefaWrapper
 * @brief Permite que notificações associadas a tarefas possam acessar a tarefa original
 * 
 * Um wrapper de tarefa contém o ponteiro para a tarefa original, e permite acessá-la.
 */
class TarefaWrapper : public FonteBase {
    private:
        const Tarefa* fonte;                      ///< Ponteiro para a tarefa que foi criada/atualizada

    public:
        //---CONSTRUTOR E DESTRUTOR---
        /**
         * @brief Constroi o wrapper
         * @param t aponta para o objeto tarefa atrelado à notificação
         */
        TarefaWrapper(const Tarefa* t);

        /**
         * @brief Destrutor padrão
         */
        ~TarefaWrapper() override;

        //---GETTERS---
        /**
         * @brief Acessa a tarefa original
         *
         * @return Tarefa* Ponteiro para a tarefa original
         */
        const Tarefa* getFonte() const;

        /**
         * @brief Encontra o autor da tarefa original
         *
         * @return int Id do autor da tarefa original
         */
        int getIdAutor() const override;

        /**
         * @brief Acessa o título da tarefa original
         *
         * @return std::string Título da tarefa original
         */
        std::string getDados() const override;

        /**
         * @brief Acessa o tipo da fonte
         *
         * @return char Tipo da fonte (Tarefa = 'T')
         */
        char getTipo() const override { return 'T'; };

        /**
         * @brief Acessa o ID da fonte
         *
         * @return int ID da fonte (ID da tarefa)
         */
        int getIdFonte() const override;

};

/** 
 * @class GrupoWrapper
 * @brief Permite que notificações associadas a grupos possam acessar o grupo original
 *
 * Um wrapper de grupo contém o ponteiro para o grupo original, e permite acessá-lo.
 */
class GrupoWrapper : public FonteBase {
    private:
        const Grupo* fonte;                       ///< Ponteiro para o grupo que foi criado/atualizado

    public:
        //---CONSTRUTOR E DESTRUTOR---
        /**
         * @brief Constroi o wrapper
         * @param g aponta para o objeto grupo atrelado à notificação
         */
        GrupoWrapper(const Grupo* g);

        /**
         * @brief Destrutor padrão
         */
        ~GrupoWrapper() override;
        //---GETTERS---
        /**
         * @brief Acessa o grupo original
         *
         * @return Grupo* Ponteiro para o grupo original
         */
        const Grupo* getFonte() const;

        /**
         * @brief Encontra o usuário que adicionou o destinatario ao grupo
         *
         * @return int Id para o autor da adição ao grupo
         */
        int getIdAutor() const override;

        /**
         * @brief Acessa o nome do grupo
         *
         * @return std::string Nome do grupo
         */
        std::string getDados() const override;

        /**
         * @brief Acessa o tipo da fonte
         *
         * @return char Tipo da fonte (Grupo = 'G')
         */        
        char getTipo() const override { return 'G'; };

        /**
         * @brief Acessa o ID da fonte
         *
         * @return int ID da fonte (ID do grupo)
         */
        int getIdFonte() const override;
};

/** 
 * @class ComentarioWrapper
 * @brief Permite que notificações associadas a comentários possam acessar o comentário original
 *
 * Um wrapper de comentário contém o ponteiro para o comentário original, e permite acessá-lo.
 */
class ComentarioWrapper : public FonteBase {
    private:
        const Comentario* fonte;                      ///< Ponteiro para o comentário que foi feito

    public:
        //---CONSTRUTOR E DESTRUTOR---
        /**
         * @brief Constroi o wrapper
         * @param c aponta para o objeto comentário atrelado à notificação
         */
        ComentarioWrapper(const Comentario* c);

        /**
         * @brief Destrutor padrão
         */
        ~ComentarioWrapper() override;

        //---GETTERS---
        /**
         * @brief Acessa o comentário feito
         *
         * @return Comentario* Ponteiro para o comentário feito
         */
        const Comentario* getFonte() const;

        /**
         * @brief Encontra o autor do comentário feito
         *
         * @return int Id do autor do comentário.
         */
        int getIdAutor() const override;

        /**
         * @brief Acessa a mensagem do comentário feito
         *
         * @return std::string Mensagem do comentário feito
         */
        std::string getDados() const override;

        /**
         * @brief Acessa o tipo da fonte
         *
         * @return char Tipo da fonte (Comentario = 'C')
         */
        char getTipo() const override { return 'C'; };
        
        /**
         * @brief Acessa o ID da fonte
         *
         * @return int ID da fonte (ID do comentário)
         */
        int getIdFonte() const override;
};

/**
 * @class Notificacao
 * @brief Representa uma notificação no sistema.
 * 
 * Uma notificação possui uma data e hora, um destinatário (usuário),
 * uma origem (tarefa, comentário, grupo, etc.) e um status de leitura.
 * Permite enviar, marcar como lida e exibir o conteúdo da notificação.
 */
class Notificacao {
    private: 
        time_t dataHora;            ///< Horário de notificação
        int idDestinatario;         ///< Usuário que receberá a notificação
        FonteBase* wrapper;           ///< Origem da notificação (tarefa, comentário, grupo, etc.)
        bool lida;                  ///< Indica se a notificação foi lida ou não

    public:
        //---CONSTRUTORES E DESTRUTORES---
        /**
         * @brief Construtor sobrecarregado para uma notificação de tarefa
         * @param idDest Id de quem receberá a notificação
         * @param tarefa Ponteiro para a fonte da notificação
         */
        Notificacao(int idDest, const Tarefa* tarefa);

        /**
         * @brief Construtor sobrecarregado para uma notificação de comentário
         * @param idDest Id de quem receberá a notificação
         * @param comentario Ponteiro para a fonte da notificação
         */
        Notificacao(int idDest, const Comentario* comentario);

        /**
         * @brief Construtor sobrecarregado para uma notificação de grupo
         * @param idDest Id de quem receberá a notificação
         * @param grupo Ponteiro para a fonte da notificação
         */
        Notificacao(int idDest, const Grupo* grupo);

        /**
         * @brief Destrutor padrão
         */
        ~Notificacao();

        //---GETTERS---
        /**
         * @brief Acessa a data e hora da notificação
         *
         * @return time_t Data e hora da notificação
         */
        time_t getDataHora() const;

        /**
         * @brief Encontra o destinatário da notificação
         *
         * @return int Id do destinatario da notificação
         */
        int getIdDestinatario() const;

        /**
         * @brief Acessa a origem da notificação
         *
         * @return auto* Ponteiro para a origem da notificação
         */
        FonteBase* getWrapper() const;

        //---METODOS---
        /**
         * @brief Verifica se a notificação foi lida
         *
         * @return true Se a notificação foi lida
         * @return false Se a notificação não foi lida
         */
        bool foiLida() const;

        /**
         * @brief Marca a notificação como lida
         */
        void marcarComoLida();

        /**
         * @brief Exibe a notificação, formatada
         */
        void exibirDados();

        /**
         * @brief Transforma os dados da notificação em um JSON, para armazenamento
         * @return Um JSON do objeto notificação transformado
         */
        json toJson() const;
};
#endif // NOTIFICACAO_HPP