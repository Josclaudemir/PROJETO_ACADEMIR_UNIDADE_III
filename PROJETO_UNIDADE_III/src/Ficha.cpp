#include "Ficha.h"
#include <iostream>
#include <iomanip>

int Ficha::proximoId = 1;

// Construtor para novos cadastros
Ficha::Ficha(std::string nome) {
    this->nome = nome;
    this->id = proximoId++;
}

// Construtor para leitura de arquivo
Ficha::Ficha(int id, std::string nome) {
    this->id = id;
    this->nome = nome;
    if (id >= proximoId) {
        proximoId = id + 1;
    }
}

// Destrutor (não deletar exercícios, apenas limpar vector)
Ficha::~Ficha() {
    exercicios.clear();
}

// Adicionar exercício à ficha
void Ficha::adicionarExercicio(Exercicio* exercicio) {
    if (exercicio != nullptr) {
        exercicios.push_back(exercicio);
    }
}

// Exibir ficha completa com exercícios e totais
void Ficha::exibirFicha() const {
    std::cout << "Ficha ID: " << id << " | " << nome << std::endl;
    std::cout << "Exercicios (" << exercicios.size() << "):\n";
    for (const auto& ex : exercicios) {
        if (ex) {
            ex->exibirDetalhes();
        }
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Tempo total (min): " << calcularTempoTotal() << " | Calorias estimadas: " << calcularCaloriasTotais() << std::endl;
}

// Calcular tempo total da ficha
double Ficha::calcularTempoTotal() const {
    double total = 0.0;
    for (const auto& ex : exercicios) {
        if (ex && ex->isAtivo()) total += ex->calcularTempoEstimado();
    }
    return total;
}

// Calcular calorias totais da ficha
double Ficha::calcularCaloriasTotais() const {
    double total = 0.0;
    for (const auto& ex : exercicios) {
        if (ex && ex->isAtivo()) total += ex->calcularCaloriasGastas();
    }
    return total;
}

// Getters
int Ficha::getId() const {
    return id;
}

std::string Ficha::getNome() const {
    return nome;
}

const std::vector<Exercicio*>& Ficha::getExercicios() const {
    return exercicios;
}

// Atualizar próximo ID
void Ficha::atualizarProximoId(int maiorId) {
    if (maiorId >= proximoId) {
        proximoId = maiorId + 1;
    }
}
