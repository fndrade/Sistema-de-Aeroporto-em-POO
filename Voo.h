#ifndef VOO_H
#define VOO_H

#include <string>
#include <vector>
#include "Aeronave.h"
#include "Pessoa.h"

class Voo {
private:
    std::string codigo;
    std::string origem;
    std::string destino;
    double distancia;

    Aeronave aeronave;
    Piloto comandante;
    Piloto primeiroOficial;

    std::string horaSaida;
    int numeroEscalas;
    double tempoEstimado; // em horas

    std::vector<Passageiro> passageiros;

public:
    Voo(std::string codigo, std::string origem, std::string destino, double distancia,
        const Aeronave& aeronave, const Piloto& comandante, const Piloto& primeiroOficial,
        const std::string& horaSaida);

    std::string getCodigo() const;
    std::string getOrigem() const;
    std::string getDestino() const;
    double getDistancia() const;
    int getNumeroEscalas() const;
    double getTempoEstimado() const;
    std::string getHoraSaida() const;
    std::string getHoraChegada() const;

    Aeronave getAeronave() const;
    Piloto getComandante() const;
    Piloto getPrimeiroOficial() const;

    std::vector<Passageiro> getPassageiros() const;
    bool adicionarPassageiro(const Passageiro& passageiro);

    std::string toCSV() const;
    static Voo fromCSV(const std::string& linha, 
                       const Aeronave& aeronave, 
                       const Piloto& comandante,
                       const Piloto& primeiroOficial);

    void calcularTempoEstimado();
    void calcularNumeroEscalas();
};

#endif
