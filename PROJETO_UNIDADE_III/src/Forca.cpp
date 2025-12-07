#include "Forca.h"
#include <iostream>
#include <iomanip>

// Construtor para novos cadastros
Forca::Forca(std::string nome, double carga, int series, int repeticoes, int tempoDescanso)
    : Exercicio(nome) {
    this->carga = carga;
    this->series = series;
    this->repeticoes = repeticoes;
    this->tempoDescanso = tempoDescanso;
}

// Construtor para leitura de arquivo
Forca::Forca(int id, std::string nome, bool ativo, double carga, int series, int repeticoes, int tempoDescanso)
    : Exercicio(id, nome, ativo) {
    this->carga = carga;
    this->series = series;
    this->repeticoes = repeticoes;
    this->tempoDescanso = tempoDescanso;
}

// Exibir detalhes do exercício
void Forca::exibirDetalhes() const {
    std::cout << "[Forca] ID: " << id << " | " << nome << " | Status: " << (ativo ? "Ativo" : "Inativo") << std::endl;
    std::cout << "  Carga (kg): " << std::fixed << std::setprecision(2) << carga
              << " | Series: " << series << " | Repeticoes: " << repeticoes
              << " | Descanso (s): " << tempoDescanso << std::endl;
}

// Calcular tempo estimado (em minutos)
double Forca::calcularTempoEstimado() const {
    double tempoSegundos = (static_cast<double>(series) * repeticoes * 3.0) + (static_cast<double>(series) * tempoDescanso);
    return tempoSegundos / 60.0;
}

// Calcular calorias gastas
double Forca::calcularCaloriasGastas() const {
    return static_cast<double>(series) * repeticoes * carga * 0.15;
}

// Retornar tipo do exercício (2 = Força)
int Forca::getTipo() const {
    return 2;
}

// Getters
double Forca::getCarga() const {
    return carga;
}

int Forca::getSeries() const {
    return series;
}

int Forca::getRepeticoes() const {
    return repeticoes;
}

int Forca::getTempoDescanso() const {
    return tempoDescanso;
}
