#include "Sistema.h"
#include "Cardio.h"
#include "Forca.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>
#include <iomanip>

Sistema::Sistema() {
    carregarDados();
}

Sistema::~Sistema() {
    // Deletar ponteiros de fichas e exercicios
    for (auto f : fichas) delete f;
    fichas.clear();

    for (auto e : exercicios) delete e;
    exercicios.clear();

    salvarDados();
}

// Carregar dados dos arquivos
void Sistema::carregarDados() {
    // Carregar exercicios.txt
    exercicios.clear();
    std::ifstream inEx("exercicios.txt");
    if (inEx.is_open()) {
        std::string linha;
        while (std::getline(inEx, linha)) {
            if (linha.empty()) continue;
            std::stringstream ss(linha);
            std::string token;
            // TIPO
            if (!std::getline(ss, token, ';')) continue;
            int tipo = std::stoi(token);
            // ID
            if (!std::getline(ss, token, ';')) continue;
            int id = std::stoi(token);
            // NOME
            if (!std::getline(ss, token, ';')) continue;
            std::string nome = token;

            if (tipo == 1) { // Cardio: DURACAO;CALORIAS;STATUS
                if (!std::getline(ss, token, ';')) continue;
                int dur = std::stoi(token);
                if (!std::getline(ss, token, ';')) continue;
                double calpm = std::stod(token);
                if (!std::getline(ss, token, ';')) continue;
                bool status = (std::stoi(token) == 1);
                Exercicio* e = new Cardio(id, nome, status, dur, calpm);
                exercicios.push_back(e);
            } else if (tipo == 2) { // Forca: CARGA;SERIES;REPETICOES;DESCANSO;STATUS
                if (!std::getline(ss, token, ';')) continue;
                double carga = std::stod(token);
                if (!std::getline(ss, token, ';')) continue;
                int series = std::stoi(token);
                if (!std::getline(ss, token, ';')) continue;
                int reps = std::stoi(token);
                if (!std::getline(ss, token, ';')) continue;
                int descanso = std::stoi(token);
                if (!std::getline(ss, token, ';')) continue;
                bool status = (std::stoi(token) == 1);
                Exercicio* e = new Forca(id, nome, status, carga, series, reps, descanso);
                exercicios.push_back(e);
            }
        }
        inEx.close();
    }

    // Carregar fichas.txt
    for (auto f : fichas) delete f;
    fichas.clear();
    std::ifstream inF("fichas.txt");
    if (inF.is_open()) {
        std::string linha;
        while (std::getline(inF, linha)) {
            if (linha.empty()) continue;
            std::stringstream ss(linha);
            std::string token;
            if (!std::getline(ss, token, ';')) continue;
            int idf = std::stoi(token);
            if (!std::getline(ss, token, ';')) continue;
            std::string nomef = token;
            if (!std::getline(ss, token, ';')) continue;
            int total = std::stoi(token);
            Ficha* f = new Ficha(idf, nomef);
            for (int i = 0; i < total; ++i) {
                if (!std::getline(ss, token, ';')) break;
                int idEx = std::stoi(token);
                Exercicio* ex = buscarExercicioPorId(idEx);
                if (ex) f->adicionarExercicio(ex);
            }
            fichas.push_back(f);
        }
        inF.close();
    }

    // Carregar historico
    historico.carregarDeArquivo();
}

// Salvar dados nos arquivos
void Sistema::salvarDados() {
    // Salvar exercicios.txt
    std::ofstream outEx("exercicios.txt");
    if (outEx.is_open()) {
        for (const auto& e : exercicios) {
            if (!e) continue;
            int tipo = e->getTipo();
            outEx << tipo << ";" << e->getId() << ";" << e->getNome() << ";";
            if (tipo == 1) {
                Cardio* c = dynamic_cast<Cardio*>(e);
                outEx << c->getDuracao() << ";" << std::fixed << std::setprecision(2) << c->getCaloriasPorMinuto() << ";" << (e->isAtivo() ? 1 : 0) << "\n";
            } else if (tipo == 2) {
                Forca* f = dynamic_cast<Forca*>(e);
                outEx << std::fixed << std::setprecision(2) << f->getCarga() << ";" << f->getSeries() << ";" << f->getRepeticoes() << ";" << f->getTempoDescanso() << ";" << (e->isAtivo() ? 1 : 0) << "\n";
            }
        }
        outEx.close();
    }

    // Salvar fichas.txt
    std::ofstream outF("fichas.txt");
    if (outF.is_open()) {
        for (const auto& f : fichas) {
            outF << f->getId() << ";" << f->getNome() << ";" << f->getExercicios().size();
            for (const auto& ex : f->getExercicios()) {
                outF << ";" << ex->getId();
            }
            outF << "\n";
        }
        outF.close();
    }

    // Salvar historico
    historico.salvarEmArquivo();
}

// Buscar exercício por ID
Exercicio* Sistema::buscarExercicioPorId(int id) {
    for (auto e : exercicios) {
        if (e && e->getId() == id) return e;
    }
    return nullptr;
}

// Buscar ficha por ID
Ficha* Sistema::buscarFichaPorId(int id) {
    for (auto f : fichas) {
        if (f && f->getId() == id) return f;
    }
    return nullptr;
}

// Cadastrar novo exercício
void Sistema::cadastrarExercicio() {
    limparTela();
    std::cout << "Cadastrar novo exercicio:\n";
    std::cout << "1 - Cardio\n2 - Forca\nOpcao: ";
    int tipo;
    std::cin >> tipo;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (tipo == 1) {
        std::string nome;
        int dur;
        double calpm;
        std::cout << "Nome: ";
        std::getline(std::cin, nome);
        std::cout << "Duracao (min): "; std::cin >> dur;
        std::cout << "Calorias por min: "; std::cin >> calpm;
        Exercicio* e = new Cardio(nome, dur, calpm);
        exercicios.push_back(e);
        std::cout << "Cardio cadastrado com ID: " << e->getId() << std::endl;
    } else if (tipo == 2) {
        std::string nome;
        double carga;
        int series, reps, descanso;
        std::cout << "Nome: ";
        std::getline(std::cin, nome);
        std::cout << "Carga (kg): "; std::cin >> carga;
        std::cout << "Series: "; std::cin >> series;
        std::cout << "Repeticoes por serie: "; std::cin >> reps;
        std::cout << "Tempo descanso (s): "; std::cin >> descanso;
        Exercicio* e = new Forca(nome, carga, series, reps, descanso);
        exercicios.push_back(e);
        std::cout << "Forca cadastrada com ID: " << e->getId() << std::endl;
    } else {
        std::cout << "Opcao invalida." << std::endl;
    }
    pausar();
}

// Listar exercícios ativos
void Sistema::listarExercicios() {
    limparTela();
    std::cout << "=== Lista de Exercicios (Ativos) ===\n";
    for (const auto& e : exercicios) {
        if (e && e->isAtivo()) {
            e->exibirDetalhes();
        }
    }
    pausar();
}

// Desativar exercício
void Sistema::excluirExercicio() {
    limparTela();
    int id;
    std::cout << "ID do exercicio a desativar: "; std::cin >> id;
    Exercicio* e = buscarExercicioPorId(id);
    if (e) {
        e->desativar();
        std::cout << "Exercicio desativado." << std::endl;
    } else {
        std::cout << "Exercicio nao encontrado." << std::endl;
    }
    pausar();
}

// Criar nova ficha
void Sistema::criarFicha() {
    limparTela();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string nome;
    std::cout << "Nome da ficha: ";
    std::getline(std::cin, nome);
    Ficha* f = new Ficha(nome);
    fichas.push_back(f);
    std::cout << "Ficha criada com ID: " << f->getId() << std::endl;
    pausar();
}

// Adicionar exercício à ficha
void Sistema::adicionarExercicioFicha() {
    limparTela();
    int idF;
    std::cout << "ID da ficha: "; std::cin >> idF;
    Ficha* f = buscarFichaPorId(idF);
    if (!f) {
        std::cout << "Ficha nao encontrada." << std::endl;
        pausar();
        return;
    }
    listarExercicios();
    int idE;
    std::cout << "ID do exercicio para adicionar: "; std::cin >> idE;
    Exercicio* e = buscarExercicioPorId(idE);
    if (!e) {
        std::cout << "Exercicio nao encontrado." << std::endl;
    } else {
        f->adicionarExercicio(e);
        std::cout << "Exercicio adicionado na ficha." << std::endl;
    }
    pausar();
}

// Listar todas as fichas
void Sistema::listarFichas() {
    limparTela();
    std::cout << "=== Fichas Cadastradas ===\n";
    for (const auto& f : fichas) {
        if (f) f->exibirFicha();
        std::cout << "--------------------------------" << std::endl;
    }
    pausar();
}

// Registrar treino realizado
void Sistema::registrarTreino() {
    limparTela();
    int idf;
    std::cout << "Selecione ID da ficha realizada: "; std::cin >> idf;
    Ficha* f = buscarFichaPorId(idf);
    if (!f) {
        std::cout << "Ficha nao encontrada." << std::endl;
        pausar();
        return;
    }
    double tempo = f->calcularTempoTotal();
    double calorias = f->calcularCaloriasTotais();
    RegistroTreino r;
    r.dataHora = getDataHoraAtual();
    r.idFicha = f->getId();
    r.nomeFicha = f->getNome();
    r.tempoTotal = tempo;
    r.caloriasTotal = calorias;
    historico.adicionarRegistro(r);
    historico.salvarEmArquivo();
    std::cout << "Treino registrado: " << r.dataHora << " | Tempo: " << tempo << " min | Calorias: " << calorias << std::endl;
    pausar();
}

// Exibir histórico de treinos
void Sistema::exibirHistorico() {
    limparTela();
    historico.exibirHistorico();
    pausar();
}
