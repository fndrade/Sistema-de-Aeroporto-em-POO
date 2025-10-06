#include "Voo.h"
#include <sstream>
#include <vector>
#include <stdexcept>
#include <cmath> // para std::ceil

// Construtor
Voo::Voo(std::string codigo, std::string origem, std::string destino, double distancia,
         const Aeronave& aeronave, const Piloto& comandante, const Piloto& primeiroOficial,
         const std::string& horaSaida)
    : codigo(codigo), origem(origem), destino(destino), distancia(distancia),
      aeronave(aeronave), comandante(comandante), primeiroOficial(primeiroOficial),
      horaSaida(horaSaida) {
    
    calcularNumeroEscalas();
    calcularTempoEstimado();
}

// Getters
std::string Voo::getCodigo() const { return codigo; }
std::string Voo::getOrigem() const { return origem; }
std::string Voo::getDestino() const { return destino; }
double Voo::getDistancia() const { return distancia; }
int Voo::getNumeroEscalas() const { return numeroEscalas; }
double Voo::getTempoEstimado() const { return tempoEstimado; }
std::string Voo::getHoraSaida() const { return horaSaida; }

std::string Voo::getHoraChegada() const {
    int hora, minuto;
    char separador;

    std::stringstream ss(horaSaida);
    ss >> hora >> separador >> minuto;

    if (ss.fail() || separador != ':') {
        return "Formato inválido";
    }

    // Separa tempo estimado
    int horasAdicionais = static_cast<int>(tempoEstimado);
    int minutosAdicionais = static_cast<int>((tempoEstimado - horasAdicionais) * 60);

    // Soma ao horário de saída
    int novaHora = hora + horasAdicionais;
    int novoMinuto = minuto + minutosAdicionais;

    // Ajuste para ultrapassar 60 minutos
    if (novoMinuto >= 60) {
        novaHora += novoMinuto / 60;
        novoMinuto %= 60;
    }

    // Ajuste para ultrapassar 24 horas (formato 24h)
    novaHora %= 24;

    // Formata com 2 dígitos
    std::ostringstream resultado;
    resultado << (novaHora < 10 ? "0" : "") << novaHora << ":"
              << (novoMinuto < 10 ? "0" : "") << novoMinuto;

    return resultado.str();
}

Aeronave Voo::getAeronave() const { return aeronave; }
Piloto Voo::getComandante() const { return comandante; }
Piloto Voo::getPrimeiroOficial() const { return primeiroOficial; }

std::vector<Passageiro> Voo::getPassageiros() const {
    return passageiros;
}

bool Voo::adicionarPassageiro(const Passageiro& passageiro) {
    if (passageiros.size() < static_cast<size_t>(aeronave.getCapacidade())) {
        passageiros.push_back(passageiro);
        return true;
    }
    return false;
}

void Voo::calcularNumeroEscalas() {
    double autonomia = aeronave.getAutonomia();
    if (autonomia == 0)
        numeroEscalas = 0;
    else
        numeroEscalas = static_cast<int>(std::ceil(distancia / autonomia)) - 1;

    if (numeroEscalas < 0)
        numeroEscalas = 0;
}

void Voo::calcularTempoEstimado() {
    double velocidade = aeronave.getVelocidadeMedia();
    if (velocidade == 0)
        tempoEstimado = 0;
    else
        tempoEstimado = (distancia / velocidade) + numeroEscalas * 1.0; // 1h por escala
}

std::string Voo::toCSV() const {
    std::stringstream ss;
    ss << codigo << "," << origem << "," << destino << "," << distancia << "," 
       << aeronave.getCodigo() << "," << comandante.getMatricula() << "," 
       << primeiroOficial.getMatricula() << "," << horaSaida << "," 
       << numeroEscalas << "," << tempoEstimado;
    return ss.str();
}

Voo Voo::fromCSV(const std::string& linha,
                 const Aeronave& aeronave,
                 const Piloto& comandante,
                 const Piloto& primeiroOficial) {
    std::stringstream ss(linha);
    std::string campo;
    std::vector<std::string> campos;

    while (std::getline(ss, campo, ',')) {
        campos.push_back(campo);
    }

    if (campos.size() < 10) {
        throw std::runtime_error("Linha CSV invalida para Voo: " + linha);
    }

    std::string codigo = campos[0];
    std::string origem = campos[1];
    std::string destino = campos[2];
    double distancia = std::stod(campos[3]);
    std::string horaSaida = campos[7];

    return Voo(codigo, origem, destino, distancia, aeronave, comandante, primeiroOficial, horaSaida);
}
