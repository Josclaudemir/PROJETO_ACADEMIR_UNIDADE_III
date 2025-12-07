#include "Historico.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include "Utils.h"

// Adicionar registro ao histórico
void Historico::adicionarRegistro(const RegistroTreino& registro) {
    registros.push_back(registro);
}

// Exibir histórico completo
void Historico::exibirHistorico() const {
    if (registros.empty()) {
        std::cout << "Historico vazio." << std::endl;
        return;
    }
    std::cout << "=== HISTORICO DE TREINOS ===" << std::endl;
    for (const auto& r : registros) {
        std::cout << r.dataHora << " | Ficha ID: " << r.idFicha << " | " << r.nomeFicha
                  << " | Tempo (min): " << std::fixed << std::setprecision(2) << r.tempoTotal
                  << " | Calorias: " << r.caloriasTotal << std::endl;
    }
}

// Getter de registros
const std::vector<RegistroTreino>& Historico::getRegistros() const {
    return registros;
}

// Carregar histórico do arquivo
void Historico::carregarDeArquivo() {
    registros.clear();
    std::ifstream in("historico.txt");
    if (!in.is_open()) return;

    std::string linha;
    while (std::getline(in, linha)) {
        if (linha.empty()) continue;
        std::stringstream ss(linha);
        std::string token;
        RegistroTreino r;

        // DATA
        if (!std::getline(ss, token, ';')) continue;
        r.dataHora = token;
        // ID_FICHA
        if (!std::getline(ss, token, ';')) continue;
        r.idFicha = std::stoi(token);
        // NOME_FICHA
        if (!std::getline(ss, token, ';')) continue;
        r.nomeFicha = token;
        // TEMPO_TOTAL
        if (!std::getline(ss, token, ';')) continue;
        r.tempoTotal = std::stod(token);
        // CALORIAS_TOTAL
        if (!std::getline(ss, token, ';')) continue;
        r.caloriasTotal = std::stod(token);

        registros.push_back(r);
    }
    in.close();
}

// Salvar histórico no arquivo
void Historico::salvarEmArquivo() const {
    std::ofstream out("historico.txt");
    if (!out.is_open()) return;
    for (const auto& r : registros) {
        out << r.dataHora << ";" << r.idFicha << ";" << r.nomeFicha << ";"
            << std::fixed << std::setprecision(2) << r.tempoTotal << ";" << r.caloriasTotal << "\n";
    }
    out.close();
}
