#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>
#include "../include/Sistema.hpp"

using namespace std;

/**
 * @brief Exibe o menu de criação (usuário, grupo, tarefa, comentário).
 * @param sistema Referência ao sistema principal.
 */
void menuCriar(Sistema&);

/**
 * @brief Exibe o menu de edição de entidades do sistema.
 * @param sistema Referência ao sistema principal.
 */
void menuEditar(Sistema&);

/**
 * @brief Exibe o menu de listagem de usuários, grupos, tarefas etc.
 * @param sistema Referência ao sistema principal.
 */
void menuListar(Sistema&);

/**
 * @brief Exibe o menu de exclusão de elementos do sistema.
 * @param sistema Referência ao sistema principal.
 */
void menuExcluir(Sistema&);

/**
 * @brief Lê uma linha de entrada do usuário exibindo um prompt.
 * 
 * @param prompt Mensagem a ser exibida antes da leitura.
 * @return string Texto digitado pelo usuário.
 */
string askLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

/**
 * @brief Limpa a tela do terminal, compatível com Windows, Linux e macOS.
 */
void limparTela() {
#ifdef _WIN32
    system("cls");   ///< Comando para limpar tela no Windows
#else
    system("clear"); ///< Comando para limpar tela em Unix-like
#endif
}

// flags de controle
bool new_notifs = false;

/**
 * @brief Função principal do programa.
 * 
 * Responsável por:
 * - Exibir o menu principal
 * - Verificar novas notificações
 * - Redirecionar para menus específicos
 * - Manter o loop principal da aplicação
 * 
 * @return int Código de saída do programa.
 */
int main() {
    Sistema sistema;

    while (true) {
        this_thread::sleep_for(std::chrono::seconds(2)); 
        limparTela();

        cout << "\n===== MENU PRINCIPAL =====\n";
        cout << "1. Criar\n";
        cout << "2. Editar\n";
        
        // Verificação de novas notificações
        for(auto notif : sistema.getNotificacoes()) {
            if (sistema.getNotificacoes().empty()) {
                new_notifs = false;
                break;
            }
            if (!notif->foiLida()) {
                new_notifs = true;
                break;
            }
            new_notifs = false;
        }

        if(new_notifs) {
            cout << "3. Listar (!Novas notificacoes!)\n";
        } else {
            cout << "3. Listar\n";
        }

        cout << "4. Excluir\n";
        cout << "0. Sair\n";
        cout << "Escolha: ";

        int op;
        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        cin.ignore();

        switch (op) {
            case 1: menuCriar(sistema); break;
            case 2: menuEditar(sistema); break;
            case 3: menuListar(sistema); break;
            case 4: menuExcluir(sistema); break;
            case 0: return 0;
            default: cout << "Opcao invalida.\n";
        }
    }
}

/* ============================================================
                        MENU CRIAR
   Criação de: usuário, grupo, tarefa e comentário
============================================================ */

/**
 * @brief Exibe o submenu de criação de entidades.
 * 
 * @param sistema Referência ao sistema principal.
 */
void menuCriarUsuario(Sistema& sistema);
void menuCriarGrupo(Sistema& sistema);
void menuCriarTarefa(Sistema& sistema);
void menuCriarComentario(Sistema& sistema);

/**
 * @brief Exibe o menu de criação e direciona conforme opção escolhida.
 * 
 * @param sistema Referência ao sistema principal.
 */
void menuCriar(Sistema& sistema) {
    cout << "\n--- CRIAR ---\n";
    cout << "1. Usuario\n";
    cout << "2. Grupo\n";
    cout << "3. Tarefa\n";
    cout << "4. Comentario\n";
    cout << "0. Voltar\n> ";

    int op;
    cin >> op; 
    cin.ignore();

    switch (op) {
        case 1: menuCriarUsuario(sistema); break;
        case 2: menuCriarGrupo(sistema); break;
        case 3: menuCriarTarefa(sistema); break;
        case 4: menuCriarComentario(sistema); break;
        default: break;
    }
}

/**
 * @brief Coleta dados e cria um novo usuário no sistema.
 * 
 * @param sistema Referência ao sistema principal.
 */
void menuCriarUsuario(Sistema& sistema) {
    string nome;
    string email;
    Usuario* u = nullptr;


/**
 * @brief Loop de criação de usuário com tratamento de erros.
 * @details Solicita nome e email, tenta criar usuário e repete em caso de conflito.
 */
while (true) {
    nome = askLine("Nome: ");
    email = askLine("Email: ");

    try {
        u = sistema.gerenciarUsuarios()->criarUsuario(nome, email);
        cout << "Usuario criado com sucesso! (ID: " << u->getId() << ")\n";
        break;   
    }
    catch (const UsuarioException& e) {
        cout << "\n[ERRO] " << e.what() << "\n";

        string msg = e.what();

        if (msg.find("Nome ja cadastrado") != string::npos) {
            cout << "Por favor, digite outro nome.\n\n";
            continue; 
        }

        if (msg.find("Email ja cadastrado") != string::npos) {
            cout << "Por favor, digite outro email.\n\n";
            continue; 
        }
    }
    catch (const std::exception& e) {
        cout << "\nErro! " << e.what() << "\n";
        cout << "Operacao abortada.\n";
        return;
    }
}
}


/**
 * @brief Cria um novo grupo no sistema.
 * @param sistema Referência ao sistema principal.
 */
void menuCriarGrupo(Sistema& sistema) {
    try {
        string nome = askLine("Nome do grupo: ");
        string descricao = askLine("Descricao: ");

        Grupo novo(nome, descricao);

        sistema.gerenciarGrupos()->adicionarGrupo(novo);

        cout << "Grupo criado!\n";
    }
    catch (const std::exception& e) {
        cerr << "Erro ao criar grupo: " << e.what() << "\n";
    }
    catch (...) {
        cerr << "Erro desconhecido ao criar grupo.\n";
    }
}


/**
 * @brief Cria uma nova tarefa com prazo, criador e possível vínculo a grupo.
 * @param sistema Referência ao sistema principal.
 */
void menuCriarTarefa(Sistema& sistema) {
    try {
        string titulo = askLine("Titulo: ");
        string descricao = askLine("Descricao: ");
        string status = askLine("Status inicial: ");
        string dataStr = askLine("Prazo (DD/MM/AAAA): ");

        // encontrar posições das barras
        size_t p1 = dataStr.find('/');
        size_t p2 = dataStr.rfind('/');

        if (p1 == string::npos || p2 == string::npos || p1 == p2) {
            cout << "Data invalida! Use o formato DD/MM/AAAA\n";
            return;
        }

        string diaStr = dataStr.substr(0, p1);
        string mesStr = dataStr.substr(p1 + 1, p2 - p1 - 1);
        string anoStr = dataStr.substr(p2 + 1);

        int dia = stoi(diaStr);
        int mes = stoi(mesStr);
        int ano = stoi(anoStr);

        tm tmPrazo = {};
        tmPrazo.tm_mday = dia;
        tmPrazo.tm_mon  = mes - 1;  
        tmPrazo.tm_year = ano - 1900;

        time_t prazo = mktime(&tmPrazo);

        if (prazo == -1) {
            cout << "Erro ao converter data.\n";
            return;
        }

        string nomeCriador = askLine("Nome do usuario criador (pesquise por nome): ");
        int idCriador = sistema.gerenciarUsuarios()->buscarIdPorNome(nomeCriador);
        if (idCriador == -1) {
            throw TarefaException("Usuario '" + nomeCriador +"' nao encontrado.");
        }

        sistema.gerenciarTarefas()->adicionarTarefa(titulo, descricao, status, prazo, idCriador);
        cout << "Tarefa criada!\n";

        string ligar = askLine("Atrelada a algum grupo? (s/n): ");
        if (!ligar.empty() && (ligar[0]=='s' || ligar[0]=='S')) {
            string nomeGrupo = askLine("Nome do grupo: ");
            int idGrupo = sistema.gerenciarGrupos()->buscarIdGrupoPorNome(nomeGrupo);
            if (idGrupo == -1) {
                throw TarefaException("Grupo nao encontrado.\n");
            }

            Grupo* g = sistema.gerenciarGrupos()->buscarGrupo(idGrupo);
            if (!g) { cout << "Erro ao obter grupo.\n"; return; }

            int idT = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(titulo);
            if (idT == -1) {
                cout << "Nao encontrei a tarefa recem-criada pelo titulo.\n";
                return;
            }

            g->adicionarTarefa(idT);

            for (auto membro : sistema.acessarGrupo(idGrupo)->getMembros()) {
                sistema.gerarNotificacao(membro, sistema.acessarTarefa(idT));
            }

            cout << "Tarefa ligada ao grupo '" << g->getNome() << "'\n";
        }
    }
    catch (const TarefaException& e) {
        cout << "Erro! " << e.what() << endl;
    }
    catch (const std::exception& e) {
        cout << "Erro inesperado: " << e.what() << "\n";
    }
}


/**
 * @brief Cria um comentário associado a uma tarefa.
 * @param sistema Referência ao sistema principal.
 */
void menuCriarComentario(Sistema& sistema) {
    try {
        string nomeAutor = askLine("Nome do autor do comentario: ");
        int idAutor = sistema.gerenciarUsuarios()->buscarIdPorNome(nomeAutor);
        if (idAutor == -1) {
            cout << "Autor nao encontrado.\n";
            return;
        }

        string tituloTarefa = askLine("Titulo da tarefa (pesquise por titulo): ");
        int idTarefa = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(tituloTarefa);
        if (idTarefa == -1) {
            cout << "Tarefa nao encontrada.\n";
            return;
        }

        string texto = askLine("Texto do comentario: ");

        bool ok = sistema.gerenciarTarefas()->adicionarComentario(idAutor, texto, idTarefa);
        if (ok) {
            const Tarefa* tarefa_comentada = sistema.acessarTarefa(idTarefa);

            sistema.gerarNotificacao(
                tarefa_comentada->getIdCriador(),
                &(sistema.acessarTarefa(idTarefa)->getComentarios().back())
            );

            cout << "Comentario criado!\n";
        } else {
            cout << "Falha ao adicionar comentario.\n";
        }
    }
    catch (const std::exception& e) {
        cerr << "Erro ao criar comentario: " << e.what() << "\n";
    }
    catch (...) {
        cerr << "Erro desconhecido ao criar comentario.\n";
    }
}


/* ============================================================
                        MENU EDITAR
   - editar usuário, grupo ou tarefa
   - para grupo as operações de add/remover/listar membros e tarefas
     são feitas via objeto Grupo (métodos da classe Grupo)
============================================================ */

/**
 * @brief Edita dados de um usuário.
 * @param sistema Referência ao sistema.
 */
void editarUsuario(Sistema& sistema);

/**
 * @brief Edita dados, membros ou tarefas de um grupo.
 * @param sistema Referência ao sistema.
 */
void editarGrupo(Sistema& sistema);

/**
 * @brief Edita dados de uma tarefa ou adiciona comentários.
 * @param sistema Referência ao sistema.
 */
void editarTarefa(Sistema& sistema);

/**
 * @brief Exibe menu principal de edição (usuario/grupo/tarefa).
 * @param sistema Referência ao sistema.
 */
void menuEditar(Sistema& sistema) {
    cout << "\n--- EDITAR ---\n";
    cout << "1. Usuario\n";
    cout << "2. Grupo\n";
    cout << "3. Tarefa\n";
    cout << "0. Voltar\n> ";

    int op;
    cin >> op; cin.ignore();

    switch (op) {
        case 1: editarUsuario(sistema); break;
        case 2: editarGrupo(sistema); break;
        case 3: editarTarefa(sistema); break;
        default: break;
    }
}

/**
 * @brief Edita um usuário encontrado pelo nome.
 * @param sistema Referência ao sistema.
 */
void editarUsuario(Sistema& sistema) {
    try {
        string nome = askLine("Nome do usuario a editar: ");
        int id = sistema.gerenciarUsuarios()->buscarIdPorNome(nome);

        if (id == -1)
            throw UsuarioException("Usuario '" + nome +"' nao encontrado.");

        string novoNome  = askLine("Novo nome: ");
        string novoEmail = askLine("Novo email: ");

        sistema.gerenciarUsuarios()->editarUsuario(id, novoNome, novoEmail);

        cout << "Usuario atualizado!\n";

    } catch (const UsuarioException& e) {
        cout << "Erro! " << e.what() << "\n";
    } catch (const std::exception& e) {
        cout << "Erro inesperado! " << e.what() << "\n";
    }
}

/**
 * @brief Menu de edição de grupos: dados, membros e tarefas.
 * @param sistema Referência ao sistema.
 */
void editarGrupo(Sistema& sistema) {
    try {
        Grupo* g = nullptr;

        // Loop para escolher um grupo válido ou sair
        while (!g) {
            string nomeGrupo = askLine("Nome do grupo a editar (ou 0 para voltar): ");
            if (nomeGrupo == "0") return;

            int idGrupo = sistema.gerenciarGrupos()->buscarIdGrupoPorNome(nomeGrupo);
            if (idGrupo == -1) {
                cout << "Grupo nao encontrado. Tente novamente.\n";
                continue;
            }

            g = sistema.gerenciarGrupos()->buscarGrupo(idGrupo);
            if (!g) {
                cout << "Erro ao obter grupo. Tente novamente.\n";
            }
        }

        int op;
        do {
            cout << "\nEditar grupo '" << g->getNome() << "':\n";
            cout << "1. Dados\n2. Usuarios (membros)\n3. Tarefas\n0. Voltar\n> ";
            cin >> op; cin.ignore();

            if (op == 1) {
                string novoNome = askLine("Novo nome (ou 0 para voltar): ");
                if (novoNome == "0") continue;

                string novaDesc = askLine("Nova descricao (ou 0 para voltar): ");
                if (novaDesc == "0") continue;

                g->setNome(novoNome);
                g->setDescricao(novaDesc);
                cout << "Dados do grupo atualizados.\n";
            }
            else if (op == 2) {
                int sub;
                cout << "1. Adicionar membro\n2. Remover membro\n3. Listar membros\n0. Voltar\n> ";
                cin >> sub; cin.ignore();

                if (sub == 1) {
                    while (true) {
                        string nomeUsuario = askLine("Nome do usuario a adicionar (ou 0 para voltar): ");
                        if (nomeUsuario == "0") break;

                        int idu = sistema.gerenciarUsuarios()->buscarIdPorNome(nomeUsuario);
                        if (idu == -1) {
                            cout << "Usuario nao encontrado. Tente novamente.\n";
                            continue;
                        }
                        g->adicionarMembro(idu);
                        sistema.gerarNotificacao(idu, g);
                        cout << "Usuario adicionado ao grupo.\n";
                        break;
                    }
                } else if (sub == 2) {
                    while (true) {
                        string nomeUsuario = askLine("Nome do usuario a remover (ou 0 para voltar): ");
                        if (nomeUsuario == "0") break;

                        int idu = sistema.gerenciarUsuarios()->buscarIdPorNome(nomeUsuario);
                        if (idu == -1) {
                            cout << "Usuario nao encontrado. Tente novamente.\n";
                            continue;
                        }
                        g->removerMembro(idu);
                        cout << "Usuario removido do grupo.\n";
                        break;
                    }
                } else if (sub == 3) {
                    auto membros = g->getMembros();
                    if (membros.empty()) {
                        cout << "Nenhum membro no grupo.\n";
                        continue;
                    }
                    g->listarMembros(sistema.gerenciarUsuarios());
                }
            }
            else if (op == 3) {
                int sub;
                cout << "1. Adicionar tarefa\n2. Remover tarefa\n3. Listar tarefas\n0. Voltar\n> ";
                cin >> sub; cin.ignore();

                if (sub == 1) {
                    while (true) {
                        string titulo = askLine("Titulo da tarefa a adicionar (ou 0 para voltar): ");
                        if (titulo == "0") break;

                        int idt = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(titulo);
                        if (idt == -1) {
                            cout << "Tarefa nao encontrada. Tente novamente.\n";
                            continue;
                        }
                        g->adicionarTarefa(idt);
                        cout << "Tarefa adicionada ao grupo.\n";
                        for(auto membro : g->getMembros()){
                            sistema.gerarNotificacao(membro, sistema.acessarTarefa(idt));
                        }
                        break;
                    }
                } else if (sub == 2) {
                    while (true) {
                        string titulo = askLine("Titulo da tarefa a remover (ou 0 para voltar): ");
                        if (titulo == "0") break;

                        int idt;
                        try {
                            idt = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(titulo);
                        } catch (const std::exception& e) {
                            cout << "Tarefa nao encontrada. Tente novamente.\n";
                            continue;
                        }

                        auto tarefasGrupo = g->getTarefas();
                        bool pertence = std::find(tarefasGrupo.begin(), tarefasGrupo.end(), idt) != tarefasGrupo.end();
                        if (!pertence) {
                            cout << "Tarefa nao pertence ao grupo. Tente novamente.\n";
                            continue;
                        }

                        g->removerTarefa(idt);
                        cout << "Tarefa removida do grupo.\n";
                        break;
                    }
                }
                else if (sub == 3) {
                    auto tarefas = g->getTarefas();
                    if (tarefas.empty()) {
                        cout << "Nenhuma tarefa no grupo.\n";
                        continue;
                    }
                    cout << "Tarefas do grupo:\n";
                    g->listarTarefas(sistema.gerenciarTarefas());
                }
            }

        } while (op != 0);

    } catch (const std::exception& e) {
        cerr << "Erro ao editar grupo: " << e.what() << "\n";
    } catch (...) {
        cerr << "Erro desconhecido ao editar grupo.\n";
    }
}

/**
 * @brief Edita título, descrição, status ou data de uma tarefa.
 * @param sistema Referência ao sistema.
 */
void editarTarefa(Sistema& sistema) {
    try {
        string titulo = askLine("Titulo da tarefa a editar: ");
        int id = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(titulo);
        if (id == -1) { cout << "Tarefa nao encontrada.\n"; return; }

        cout << "1. Editar dados\n2. Adicionar comentario\n0. Voltar\n> ";
        int op; cin >> op; cin.ignore();

        if (op == 1) {
            string novoTitulo = askLine("Novo titulo: ");
            string novaDesc   = askLine("Nova descricao: ");
            string novoStatus = askLine("Novo status: ");

            Tarefa* t = sistema.gerenciarTarefas()->buscarTarefa(id);
            time_t novoPrazo = t->getDataDeEntrega();

            cout << "Deseja editar a data de entrega? (s/n): ";
            string resp;
            getline(cin, resp);

            if (!resp.empty() && (resp[0] == 's' || resp[0] == 'S')) {

                string dataStr = askLine("Nova data (DD/MM/AAAA): ");

                size_t p1 = dataStr.find('/');
                size_t p2 = dataStr.find('/', p1 + 1);

                if (p1 == string::npos || p2 == string::npos) {
                    cout << "Formato invalido!\n";
                    return;
                }

                int dia = stoi(dataStr.substr(0, p1));
                int mes = stoi(dataStr.substr(p1 + 1, p2 - p1 - 1));
                int ano = stoi(dataStr.substr(p2 + 1));

                tm tmPrazo = {};
                tmPrazo.tm_mday = dia;
                tmPrazo.tm_mon  = mes - 1;
                tmPrazo.tm_year = ano - 1900;

                novoPrazo = mktime(&tmPrazo);

                if (novoPrazo == -1) {
                    cout << "Erro ao converter data.\n";
                    return;
                }
            }

            sistema.gerenciarTarefas()->editarTarefa(
                id,
                novoTitulo,
                novaDesc,
                novoStatus,
                novoPrazo
            );

            cout << "Tarefa atualizada.\n";
        }

        else if (op == 2) {
            string nomeAutor = askLine("Nome do autor do comentario: ");
            int idAutor = sistema.gerenciarUsuarios()->buscarIdPorNome(nomeAutor);
            if (idAutor == -1) { cout << "Autor nao encontrado.\n"; return; }

            string texto = askLine("Texto do comentario: ");
            bool ok = sistema.gerenciarTarefas()->adicionarComentario(idAutor, texto, id);

            sistema.gerarNotificacao(
                sistema.acessarTarefa(id)->getIdCriador(),
                &(sistema.acessarTarefa(id)->getComentarios().back())
            );

            if (ok) cout << "Comentario adicionado.\n";
            else    cout << "Falha ao adicionar comentario.\n";
        }
    }
    catch (TarefaException& e) {
        cout << "Erro! " << e.what() << endl;
    }
    catch (const std::exception& e) {
        cout << "Erro inesperado! " << e.what() << "\n";
    }
}



/* ============================================================
                        MENU LISTAR
   - Notificações, usuários, grupos, tarefas
   - sem pedir ids (usa buscas por nome quando necessário)
============================================================ */

/**
 * @brief Exibe o menu de listagem e executa a opção escolhida.
 * @param sistema Sistema principal.
 */
void menuListar(Sistema& sistema) {
    cout << "\n--- LISTAR ---\n";
    cout << "1. Notificacoes de usuario\n";
    cout << "2. Usuarios (geral)\n";
    cout << "3. Grupos (geral)\n";
    cout << "4. Tarefas (geral)\n";
    cout << "5. Comentario de uma tarefa \n";
    cout << "0. Voltar\n> ";

    int op; cin >> op; cin.ignore();

    if (op == 1) {
        string nome = askLine("Nome do usuario para listar notificacoes: ");
        int id = sistema.gerenciarUsuarios()->buscarIdPorNome(nome);
        if (id == -1) { cout << "Usuario nao encontrado.\n"; return; }
        sistema.exibirNotificacoesDoUsuario(id);
    }
    else if (op == 2) {
        try {
            auto lista = sistema.gerenciarUsuarios()->listarUsuarios();

            cout << "\n-- LISTA DE USUARIOS --\n";
            for (auto* u : lista) {
                cout << "ID: " << u->getId()
                     << " | Nome: " << u->getNome()
                     << " | Email: " << u->getEmail()
                     << "\n";
            }
            cout << endl;
        }
        catch (const UsuarioException& e) {
            cout << "Erro: " << e.what() << "\n";
        }
    }

    else if (op == 3) {
        try {
            auto grupos = sistema.gerenciarGrupos()->getGrupos();
            if (grupos.empty()) {
                cout << "Nenhum grupo cadastrado.\n";
            } else {
                sistema.gerenciarGrupos()->listarGrupos();
            }
        }
        catch (const std::exception& e) {
            cerr << "Erro ao listar grupos: " << e.what() << "\n";
        }
        catch (...) {
            cerr << "Erro desconhecido ao listar grupos.\n";
        }
    }

    else if (op == 4) {
        try {
            sistema.gerenciarTarefas()->listarTarefas();
        }
        catch (TarefaException& e) {
            cout << "Erro! " << e.what() << endl;
        }
    }

    else if (op == 5) {
        try {
            string titulo = askLine("Nome da tarefa para listar comentarios: ");
            int id = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(titulo);
            sistema.gerenciarTarefas()->listarComentarios(id);
        }
        catch (TarefaException& e) {
            cout << "Erro! " << e.what() << endl;
        }
    }
}

/* ============================================================
                        MENU EXCLUIR
   - Excluir usuario, grupo, tarefa (busca por nome/titulo)
============================================================ */

void excluirUsuario(Sistema& sistema);
void excluirGrupo(Sistema& sistema);
void excluirTarefa(Sistema& sistema);

/**
 * @brief Exibe menu de exclusão e executa a opção escolhida.
 * @param sistema Sistema principal.
 */
void menuExcluir(Sistema& sistema) {
    cout << "\n--- EXCLUIR ---\n";
    cout << "1. Usuario\n";
    cout << "2. Grupo\n";
    cout << "3. Tarefa\n";
    cout << "0. Voltar\n> ";

    int op; cin >> op; cin.ignore();

    switch (op) {
        case 1: excluirUsuario(sistema); break;
        case 2: excluirGrupo(sistema); break;
        case 3: excluirTarefa(sistema); break;
        default: break;
    }
}

/**
 * @brief Exclui um usuário pelo nome.
 * @param sistema Sistema principal.
 */
void excluirUsuario(Sistema& sistema) {
    try {
        string nome = askLine("Nome do usuario a excluir: ");
        int id = sistema.gerenciarUsuarios()->buscarIdPorNome(nome);

        if (id == -1)
            throw UsuarioException("Usuario nao encontrado: " + nome);

        if (sistema.gerenciarUsuarios()->removerUsuario(id)) {
            cout << "Usuario excluido!\n";
        }

    } catch (const UsuarioException& e) {
        cout << "Erro: " << e.what() << "\n";
    } catch (const std::exception& e) {
        cout << "Erro inesperado: " << e.what() << "\n";
    }
}

/**
 * @brief Exclui um grupo pelo nome.
 * @param sistema Sistema principal.
 */
void excluirGrupo(Sistema& sistema) {
    try {
        while (true) {
            string nome = askLine("Nome do grupo a excluir (ou 0 para voltar): ");
            if (nome == "0") return;

            int id = sistema.gerenciarGrupos()->buscarIdGrupoPorNome(nome);
            if (id == -1) {
                cout << "Grupo nao encontrado. Tente novamente.\n";
                continue;
            }

            sistema.gerenciarGrupos()->removerGrupo(id);
            cout << "Grupo excluido!\n";
            break;
        }
    }
    catch (const std::exception& e) {
        cerr << "Erro ao excluir grupo: " << e.what() << "\n";
    }
    catch (...) {
        cerr << "Erro desconhecido ao excluir grupo.\n";
    }
}

/**
 * @brief Exclui uma tarefa pelo título.
 * @param sistema Sistema principal.
 */
void excluirTarefa(Sistema& sistema) {
   try {
        string titulo = askLine("Titulo da tarefa a excluir: ");
        int id = sistema.gerenciarTarefas()->buscarIdTarefaPorTitulo(titulo);
        if (id == -1) { cout << "Tarefa nao encontrada.\n"; return; }

        if (sistema.gerenciarTarefas()->excluirTarefa(id))
            cout << "Tarefa excluida!\n";
    }
    catch (TarefaException& e) {
        cout << "Erro! " << e.what() << endl;
    }
    catch (const std::exception& e) {
        cout << "Erro inesperado: " << e.what() << "\n";
    }
}
