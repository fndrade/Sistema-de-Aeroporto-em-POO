#ifndef AERONAVE_H
#define AERONAVE_H

#include <string>

class Aeronave {
private:
    std::string codigo;
    std::string modelo;
    int capacidade;
    double velocidadeMedia; // milhas por hora
    double autonomia;       // distância em milhas

public:
    // Construtor
    Aeronave(std::string codigo, std::string modelo, int capacidade, double velocidadeMedia, double autonomia);

    // Getters e Setters
    std::string getCodigo() const;
    std::string getModelo() const;
    int getCapacidade() const;
    double getVelocidadeMedia() const;
    double getAutonomia() const;

    void setModelo(const std::string& modelo);
    void setCapacidade(int capacidade);
    void setVelocidadeMedia(double velocidadeMedia);
    void setAutonomia(double autonomia);

    // Métodos para salvar/carregar em CSV
    std::string toCSV() const;
    static Aeronave fromCSV(const std::string& linha);
};

#endif
