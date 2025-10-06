#include "Pessoa.h"
#include <sstream>
#include <vector>
#include <stdexcept>

// ===== PESSOA =====
Pessoa::Pessoa(std::string nome) : nome(nome) {}

std::string Pessoa::getNome() const {
    return nome;
}

void Pessoa::setNome(const std::string& nome) {
    this->nome = nome;
}

// ===== PILOTO =====
Piloto::Piloto(std::string nome, std::string matricula, std::string breve, int horasVoo)
    : Pessoa(nome), matricula(matricula), breve(breve), horasVoo(horasVoo) {}

std::string Piloto::getMatricula() const {
    return matricula;
}

std::string Piloto::getBreve() const {
    return breve;
}

int Piloto::getHorasVoo() const {
    return horasVoo;
}

void Piloto::setBreve(const std::string& breve) {
    this->breve = breve;
}

void Piloto::setHorasVoo(int horas) {
    this->horasVoo = horas;
}

std::string Piloto::toCSV() const {
    std::stringstream ss;
    ss << "P," << nome << "," << matricula << "," << breve << "," << horasVoo;
    return ss.str();
}

Piloto Piloto::fromCSV(const std::string& linha) {
    std::stringstream ss(linha);
    std::string campo;
    std::vector<std::string> campos;

    while (std::getline(ss, campo, ',')) {
        campos.push_back(campo);
    }

    if (campos.size() != 5 || campos[0] != "P") {
        throw std::runtime_error("Linha CSV invalida para Piloto: " + linha);
    }

    std::string nome = campos[1];
    std::string matricula = campos[2];
    std::string breve = campos[3];
    int horas = std::stoi(campos[4]);

    return Piloto(nome, matricula, breve, horas);
}

// ===== PASSAGEIRO =====
Passageiro::Passageiro(std::string nome, std::string cpf, std::string numeroBilhete)
    : Pessoa(nome), cpf(cpf), numeroBilhete(numeroBilhete) {}

std::string Passageiro::getCPF() const {
    return cpf;
}

std::string Passageiro::getNumeroBilhete() const {
    return numeroBilhete;
}

void Passageiro::setCPF(const std::string& cpf) {
    this->cpf = cpf;
}

void Passageiro::setNumeroBilhete(const std::string& numeroBilhete) {
    this->numeroBilhete = numeroBilhete;
}

std::string Passageiro::toCSV() const {
    std::stringstream ss;
    ss << "X," << nome << "," << cpf << "," << numeroBilhete;
    return ss.str();
}

Passageiro Passageiro::fromCSV(const std::string& linha) {
    std::stringstream ss(linha);
    std::string campo;
    std::vector<std::string> campos;

    while (std::getline(ss, campo, ',')) {
        campos.push_back(campo);
    }

    if (campos.size() != 4 || campos[0] != "X") {
        throw std::runtime_error("Linha CSV invalida para Passageiro: " + linha);
    }

    std::string nome = campos[1];
    std::string cpf = campos[2];
    std::string bilhete = campos[3];

    return Passageiro(nome, cpf, bilhete);
}
