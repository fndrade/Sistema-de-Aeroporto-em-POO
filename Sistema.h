#ifndef SISTEMA_H
#define SISTEMA_H

#include <vector>
#include "Aeronave.h"
#include "Pessoa.h"
#include "Voo.h"

class Sistema {
private:
    std::vector<Aeronave> aeronaves;
    std::vector<Piloto> pilotos;
    std::vector<Passageiro> passageiros;
    std::vector<Voo> voos;

public:
    Sistema();

    // Métodos de CRUD
    void cadastrarAeronave();
    void cadastrarPiloto();
    void cadastrarPassageiro();
    void criarVoo();
    void embarcarPassageiroEmVoo();
    void listarVoos() const;
    void listarPassageirosDeVoo() const;

    void gerarRelatoriosEstatisticas() const;

    // Persistência
    void carregarDados();
    void salvarDados() const;
};

#endif
