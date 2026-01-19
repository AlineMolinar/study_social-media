        #include "../include/Notificacao.hpp"
        #include "../include/Tarefa.hpp"
        #include "../include/Comentario.hpp"
        #include "../include/Grupo.hpp"
        #include <iostream>
        #include <ctime>

        //---GRUPOWRAPPER: CONSTRUTOR E DESTRUTOR---
        /**
         * @brief Constroi o wrapper
         * @param g aponta para o objeto grupo atrelado à notificação
         */
        GrupoWrapper::GrupoWrapper(const Grupo* g)
            : fonte(g){}

        /**
         * @brief Destrutor padrão
         */
        GrupoWrapper::~GrupoWrapper(){}

        //---GRUPOWRAPPER: GETTERS---
        /**
         * @brief Acessa o grupo original
         *
         * @return Grupo* Ponteiro para o grupo original
         */
        const Grupo* GrupoWrapper::getFonte() const {
            return fonte;
        }

        /**
         * @brief Encontra o usuário que adicionou o destinatario ao grupo
         *
         * @return int Id para o autor da adição ao grupo
         */
        int GrupoWrapper::getIdAutor() const {
            return -1; // Não há um autor específico para a adição ao grupo
        }

        /**
         * @brief Acessa o nome do grupo
         *
         * @return std::string Nome do grupo
         */
        std::string GrupoWrapper::getDados() const {
            return "Foi adicionado(a) ao grupo " + fonte->getNome();
        }

        /**
         * @brief Acessa o ID da fonte
         *
         * @return int ID da fonte (ID do grupo)
         */
        int GrupoWrapper::getIdFonte() const {
            return fonte->getId();
        }




        //---TAREFAWRAPPER: CONSTRUTOR E DESTRUTOR---
        /**
         * @brief Constroi o wrapper
         * @param t aponta para o objeto tarefa atrelado à notificação
         */
        TarefaWrapper::TarefaWrapper(const Tarefa* t) : fonte(t) {}

        /**
         * @brief Destrutor padrão
         */
        TarefaWrapper::~TarefaWrapper(){}

        //---TAREFAWRAPPER: GETTERS---
        /**
         * @brief Acessa a tarefa original
         *
         * @return Tarefa* Ponteiro para a tarefa original
         */
        const Tarefa* TarefaWrapper::getFonte() const {
            return fonte;
        }
        
        /**
         * @brief Encontra o autor da tarefa original
         *
         * @return int Id do autor da tarefa original
         */
        int TarefaWrapper::getIdAutor() const {
            return fonte->getIdCriador();
        }

        /**
         * @brief Acessa o título da tarefa original
         *
         * @return std::string Título da tarefa original
         */
        std::string TarefaWrapper::getDados() const {
            return "A tarefa " + fonte->getTitulo() + " foi adicionada a um grupo que voce participa.";
        }

        /**
         * @brief Acessa o ID da fonte
         *
         * @return int ID da fonte (ID da tarefa)
         */
        int TarefaWrapper::getIdFonte() const {
            return fonte->getId();
        }

        //---COMENTARIOWRAPPER: CONSTRUTOR E DESTRUTOR---
        /**
         * @brief Constroi o wrapper
         * @param c aponta para o objeto comentário atrelado à notificação
         */
        ComentarioWrapper::ComentarioWrapper(const Comentario* c) : fonte(c) {}
        
        /**
         * @brief Destrutor padrão
         */
        ComentarioWrapper::~ComentarioWrapper() {}

        //---COMENTARIOWRAPPER: GETTERS---
        /**
         * @brief Acessa o comentário feito
         *
         * @return Comentario* Ponteiro para o comentário feito
         */
        const Comentario* ComentarioWrapper::getFonte() const {
            return fonte;
        }
        
        /**
         * @brief Encontra o autor do comentário feito
         *
         * @return int Id do autor do comentário.
         */
        int ComentarioWrapper::getIdAutor() const {
            return fonte->getIdAutor();
        }

        /**
         * @brief Acessa a mensagem do comentário feito
         *
         * @return std::string Mensagem do comentário feito
         */
        std::string ComentarioWrapper::getDados() const {
            return "Comentário em tarefa de ID " + std::to_string(fonte->getIdTarefa()) + " \"" + fonte->getTexto() + "\"";
        }
        
        /**
         * @brief Acessa o ID da fonte
         *
         * @return int ID da fonte (ID do comentário)
         */
        int ComentarioWrapper::getIdFonte() const {
            return fonte->getId();
        }



        //---NOTIF: CONSTRUTORES E DESTRUTORES---
        /**
         * @brief Construtor sobrecarregado para uma notificação de tarefa
         * @param idDest Id de quem receberá a notificação
         * @param tarefa Ponteiro para a fonte da notificação
         */
        Notificacao::Notificacao(int idDest, const Tarefa* tarefa)
            : idDestinatario(idDest), wrapper(new TarefaWrapper(tarefa)), lida(false) {
            dataHora = std::time(nullptr);
        }

        /**
         * @brief Construtor sobrecarregado para uma notificação de comentário
         * @param idDest Id de quem receberá a notificação
         * @param comentario Ponteiro para a fonte da notificação
         */
        Notificacao::Notificacao(int idDest, const Comentario* comentario)
            : idDestinatario(idDest), wrapper(new ComentarioWrapper(comentario)), lida(false) {
            dataHora = std::time(nullptr);
        }
        
        /**
         * @brief Construtor sobrecarregado para uma notificação de grupo
         * @param idDest Id de quem receberá a notificação
         * @param grupo Ponteiro para a fonte da notificação
         */
        Notificacao::Notificacao(int idDest, const Grupo* grupo)
            : idDestinatario(idDest), wrapper(new GrupoWrapper(grupo)), lida(false) {
            dataHora = std::time(nullptr);
        }

        /**
         * @brief Destrutor padrão
         */
        Notificacao::~Notificacao() {
            delete wrapper;
        }

        //---NOTIF: GETTERS---
        /**
         * @brief Acessa a data e hora da notificação
         *
         * @return time_t Data e hora da notificação
         */
        time_t Notificacao::getDataHora() const {
            return dataHora;
        }  

        /**
         * @brief Encontra o destinatário da notificação
         *
         * @return int Id do destinatario da notificação
         */
        int Notificacao::getIdDestinatario() const {
            return idDestinatario;
        }

        /**
         * @brief Acessa a origem da notificação
         *
         * @return auto* Ponteiro para a origem da notificação
         */
        FonteBase* Notificacao::getWrapper() const {
            return wrapper;
        }

        //---NOTIF: METODOS---
        /**
         * @brief Verifica se a notificação foi lida
         *
         * @return true Se a notificação foi lida
         * @return false Se a notificação não foi lida
         */
        bool Notificacao::foiLida() const {
            return lida;
        }

        /**
         * @brief Marca a notificação como lida
         */
        void Notificacao::marcarComoLida() {
            lida = true;
        }

        /**
         * @brief Exibe a notificação, formatada
         */
        void Notificacao::exibirDados() {
            std::cout << "-----------------------------------\n";
            std::cout << "Data/Hora: " << std::ctime(&dataHora) << "\n";
            std::cout << wrapper->getDados() << "\n";
            std::cout << "-----------------------------------\n";
            marcarComoLida();
        }

        /**
         * @brief Transforma os dados da notificação em um JSON, para armazenamento
         * @return Um JSON do objeto notificação transformado
         */
        json Notificacao::toJson() const {
            json j_notificacao;
                j_notificacao["dataHora"] = getDataHora();
                j_notificacao["idDestinatario"] = getIdDestinatario();
                j_notificacao["idFonte"] = getWrapper()->getIdFonte();
                j_notificacao["tipoFonte"] = std::string(1, getWrapper()->getTipo());
            return j_notificacao;
        }

