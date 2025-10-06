#include "Aeronave.h"
#include <sstream>  // para std::stringstream
#include <vector>   // para std::vector
#include <stdexcept> // para exceções

// Construtor
Aeronave::Aeronave(std::string codigo, std::string modelo, int capacidade, double velocidadeMedia, double autonomia)
    : codigo(codigo), modelo(modelo), capacidade(capacidade), velocidadeMedia(velocidadeMedia), autonomia(autonomia) {}

// Getters
std::string Aeronave::getCodigo() const {
    return codigo;
}

std::string Aeronave::getModelo() const {
    return modelo;
}

int Aeronave::getCapacidade() const {
    return capacidade;
}

double Aeronave::getVelocidadeMedia() const {
    return velocidadeMedia;
}

double Aeronave::getAutonomia() const {
    return autonomia;
}

// Setters
void Aeronave::setModelo(const std::string& modelo) {
    this->modelo = modelo;
}

void Aeronave::setCapacidade(int capacidade) {
    this->capacidade = capacidade;
}

void Aeronave::setVelocidadeMedia(double velocidadeMedia) {
    this->velocidadeMedia = velocidadeMedia;
}

void Aeronave::setAutonomia(double autonomia) {
    this->autonomia = autonomia;
}

// Serialização para CSV
std::string Aeronave::toCSV() const {
    std::stringstream ss;
    ss << codigo << "," << modelo << "," << capacidade << "," << velocidadeMedia << "," << autonomia;
    return ss.str();
}

// Desserialização a partir de linha CSV
Aeronave Aeronave::fromCSV(const std::string& linha) {
    std::stringstream ss(linha);
    std::string campo;
    std::vector<std::string> campos;

    while (std::getline(ss, campo, ',')) {
        campos.push_back(campo);
    }

    if (campos.size() != 5) {
        throw std::runtime_error("Linha CSV invalida para Aeronave: " + linha);
    }

    std::string codigo = campos[0];
    std::string modelo = campos[1];
    int capacidade = std::stoi(campos[2]);
    double velocidade = std::stod(campos[3]);
    double autonomia = std::stod(campos[4]);

    return Aeronave(codigo, modelo, capacidade, velocidade, autonomia);
}
