#include "Sistema.h"
#include <iostream>
#include <limits>       // std::numeric_limits
#include <fstream>
#include <sstream>

using namespace std;

Sistema::Sistema() {
    // Nada necessário agora
}

void Sistema::cadastrarAeronave() {
    string codigo, modelo;
    int capacidade;
    double velocidade, autonomia;

    cout << "=== Cadastro de Aeronave ===" << endl;

    cout << "Codigo: ";
    cin >> codigo;

    cout << "Modelo: ";
    cin.ignore();
    getline(cin, modelo);

    cout << "Capacidade de passageiros: ";
    cin >> capacidade;

    cout << "Velocidade media (mph): ";
    cin >> velocidade;

    cout << "Autonomia (milhas): ";
    cin >> autonomia;

    Aeronave nova(codigo, modelo, capacidade, velocidade, autonomia);
    aeronaves.push_back(nova);

    cout << "Aeronave cadastrada com sucesso!\n" << endl;
}

void Sistema::cadastrarPiloto() {
    string nome, matricula, breve;
    int horas;

    cout << "=== Cadastro de Piloto ===" << endl;

    cin.ignore(); // Limpar buffer
    cout << "Nome: ";
    getline(cin, nome);

    cout << "Matricula: ";
    getline(cin, matricula);

    cout << "Breve: ";
    getline(cin, breve);

    cout << "Horas de voo: ";
    cin >> horas;

    Piloto piloto(nome, matricula, breve, horas);
    pilotos.push_back(piloto);

    cout << "Piloto cadastrado com sucesso!\n" << endl;
}

void Sistema::cadastrarPassageiro() {
    string nome, cpf, bilhete;

    cout << "=== Cadastro de Passageiro ===" << endl;

    cin.ignore(); // Limpar buffer
    cout << "Nome: ";
    getline(cin, nome);

    cout << "CPF: ";
    getline(cin, cpf);

    cout << "Numero do bilhete: ";
    getline(cin, bilhete);

    Passageiro passageiro(nome, cpf, bilhete);
    passageiros.push_back(passageiro);

    cout << "Passageiro cadastrado com sucesso!\n" << endl;
}


void Sistema::criarVoo() {
    string codigo, origem, destino, horaSaida;
    double distancia;

    cout << "=== Criacao de Voo ===" << endl;

    cout << "Codigo do voo: ";
    cin >> codigo;

    cin.ignore();
    cout << "Origem: ";
    getline(cin, origem);

    cout << "Destino: ";
    getline(cin, destino);

    cout << "Distancia da viagem (milhas): ";
    cin >> distancia;

    cin.ignore();
    cout << "Hora de saida prevista (formato HH:MM): ";
    getline(cin, horaSaida);

    // === Escolher aeronave ===
    if (aeronaves.empty()) {
        cout << "Nenhuma aeronave cadastrada.\n";
        return;
    }

    cout << "\nSelecione a aeronave:\n";
    for (size_t i = 0; i < aeronaves.size(); ++i) {
        cout << i << " - " << aeronaves[i].getCodigo() << " (" << aeronaves[i].getModelo() << ")\n";
    }

    int idxAeronave;
    cout << "Digite o indice da aeronave: ";
    cin >> idxAeronave;

    if (idxAeronave < 0 || idxAeronave >= static_cast<int>(aeronaves.size())) {
        cout << "Indice invalido!\n";
        return;
    }

    // === Escolher comandante ===
    if (pilotos.size() < 2) {
        cout << "Numero insuficiente de pilotos cadastrados.\n";
        return;
    }

    cout << "\nSelecione o comandante:\n";
    for (size_t i = 0; i < pilotos.size(); ++i) {
        cout << i << " - " << pilotos[i].getMatricula() << " (" << pilotos[i].getNome() << ")\n";
    }

    int idxComandante;
    cout << "Digite o indice do comandante: ";
    cin >> idxComandante;

    if (idxComandante < 0 || idxComandante >= static_cast<int>(pilotos.size())) {
        cout << "Indice invalido!\n";
        return;
    }

    // === Escolher primeiro oficial ===
    int idxOficial;
    cout << "Digite o indice do primeiro oficial (diferente do comandante): ";
    cin >> idxOficial;

    if (idxOficial < 0 || idxOficial >= static_cast<int>(pilotos.size()) || idxOficial == idxComandante) {
        cout << "Indice invalido!\n";
        return;
    }

    Aeronave aeronave = aeronaves[idxAeronave];
    Piloto comandante = pilotos[idxComandante];
    Piloto primeiroOficial = pilotos[idxOficial];

    // Cria o voo com todos os dados
    Voo novoVoo(codigo, origem, destino, distancia, aeronave, comandante, primeiroOficial, horaSaida);
    voos.push_back(novoVoo);

    cout << "Voo criado com sucesso!\n" << endl;
}

void Sistema::embarcarPassageiroEmVoo() {
    if (voos.empty()) {
        cout << "Nenhum voo cadastrado.\n";
        return;
    }

    if (passageiros.empty()) {
        cout << "Nenhum passageiro cadastrado.\n";
        return;
    }

    cout << "=== Embarcar Passageiro em Voo ===" << endl;

    // Listar voos
    for (size_t i = 0; i < voos.size(); ++i) {
        cout << i << " - Voo " << voos[i].getCodigo()
             << " (" << voos[i].getOrigem() << " -> " << voos[i].getDestino() << ")\n";
    }

    int idxVoo;
    cout << "Digite o indice do voo: ";
    cin >> idxVoo;

    if (idxVoo < 0 || idxVoo >= static_cast<int>(voos.size())) {
        cout << "Indice de voo invalido.\n";
        return;
    }

    Voo& vooSelecionado = voos[idxVoo];

    // Verificar se há espaço
    if (vooSelecionado.getPassageiros().size() >= static_cast<size_t>(vooSelecionado.getAeronave().getCapacidade())) {
        cout << "Aeronave lotada. Nao e possivel embarcar mais passageiros.\n";
        return;
    }

    // Listar passageiros disponíveis
    for (size_t i = 0; i < passageiros.size(); ++i) {
        cout << i << " - " << passageiros[i].getNome() << " (CPF: " << passageiros[i].getCPF() << ")\n";
    }

    int idxPassageiro;
    cout << "Digite o indice do passageiro: ";
    cin >> idxPassageiro;

    if (idxPassageiro < 0 || idxPassageiro >= static_cast<int>(passageiros.size())) {
        cout << "Indice de passageiro invalido.\n";
        return;
    }

    const Passageiro& passageiro = passageiros[idxPassageiro];

    bool sucesso = vooSelecionado.adicionarPassageiro(passageiro);
    if (sucesso) {
        cout << "Passageiro embarcado com sucesso!\n";
    } else {
        cout << "Falha ao embarcar passageiro.\n";
    }
}

void Sistema::listarVoos() const {
    if (voos.empty()) {
        cout << "Nenhum voo cadastrado.\n";
        return;
    }

    cout << "=== Lista de Voos ===" << endl;

    for (const Voo& voo : voos) {
        cout << "Codigo: " << voo.getCodigo() << endl;
        cout << "Aeronave: " << voo.getAeronave().getCodigo()
             << " (" << voo.getAeronave().getModelo() << ")" << endl;
        cout << "Comandante (matricula): " << voo.getComandante().getMatricula() << endl;
        cout << "Origem: " << voo.getOrigem() << " | Destino: " << voo.getDestino() << endl;
        cout << "Hora de saida: " << voo.getHoraSaida()
             << " | Hora de chegada prevista: " << voo.getHoraChegada() << endl;
        cout << "Numero de passageiros: " << voo.getPassageiros().size() << endl;
        cout << "----------------------------------------" << endl;
    }
}


void Sistema::listarPassageirosDeVoo() const {
    if (voos.empty()) {
        cout << "Nenhum voo cadastrado.\n";
        return;
    }

    cout << "=== Lista de Passageiros por Voo ===" << endl;

    // Listar voos
    for (size_t i = 0; i < voos.size(); ++i) {
        cout << i << " - Voo " << voos[i].getCodigo()
             << " (" << voos[i].getOrigem() << " -> " << voos[i].getDestino() << ")\n";
    }

    int idxVoo;
    cout << "Digite o indice do voo: ";
    cin >> idxVoo;

    if (idxVoo < 0 || idxVoo >= static_cast<int>(voos.size())) {
        cout << "Indice de voo invalido.\n";
        return;
    }

    const Voo& vooSelecionado = voos[idxVoo];

    cout << "\nAeronave: " << vooSelecionado.getAeronave().getCodigo()
         << " (" << vooSelecionado.getAeronave().getModelo() << ")" << endl;

    const auto& passageiros = vooSelecionado.getPassageiros();

    if (passageiros.empty()) {
        cout << "Nenhum passageiro embarcado nesse voo.\n";
    } else {
        cout << "Passageiros embarcados:\n";
        for (const auto& p : passageiros) {
            cout << "- " << p.getNome() << " (CPF: " << p.getCPF() << ")\n";
        }
    }
}

void Sistema::gerarRelatoriosEstatisticas() const {
    cout << "=== Relatorios e Estatisticas ===\n";

    // 1. Total de voos
    cout << "Total de voos cadastrados: " << voos.size() << endl;

    // 2. Media de passageiros por voo
    int totalPassageiros = 0;
    for (const auto& voo : voos) {
        totalPassageiros += voo.getPassageiros().size();
    }
    double media = voos.empty() ? 0 : (double)totalPassageiros / voos.size();
    cout << "Media de passageiros por voo: " << media << endl;

    // 3. Voo com mais passageiros
    int maxPassageiros = 0;
    std::string vooMaisCheio = "N/A";
    for (const auto& voo : voos) {
        if ((int)voo.getPassageiros().size() > maxPassageiros) {
            maxPassageiros = voo.getPassageiros().size();
            vooMaisCheio = voo.getCodigo();
        }
    }
    cout << "Voo com mais passageiros: " << vooMaisCheio << " (" << maxPassageiros << " passageiros)\n";

    // 4. Piloto com mais horas de voo
    if (!pilotos.empty()) {
        const Piloto* maisExperiente = &pilotos[0];
        for (const auto& piloto : pilotos) {
            if (piloto.getHorasVoo() > maisExperiente->getHorasVoo()) {
                maisExperiente = &piloto;
            }
        }
        cout << "Piloto mais experiente: " << maisExperiente->getNome()
             << " (" << maisExperiente->getHorasVoo() << " horas de voo)\n";
    }

    cout << "----------------------------------------\n";
}


void Sistema::salvarDados() const {
    // Salvar aeronaves
    ofstream arquivoAeronaves("aeronaves.csv");
    for (const auto& a : aeronaves) {
        arquivoAeronaves << a.toCSV() << '\n';
    }

    // Salvar pessoas
    ofstream arquivoPessoas("pessoas.csv");
    for (const auto& p : pilotos) {
        arquivoPessoas << p.toCSV() << '\n';
    }
    for (const auto& p : passageiros) {
        arquivoPessoas << p.toCSV() << '\n';
    }

    // Salvar voos
    ofstream arquivoVoos("voos.csv");
    for (const auto& v : voos) {
        arquivoVoos << v.toCSV();

        // Salvar passageiros embarcados como extensão do CSV do voo
        for (const auto& p : v.getPassageiros()) {
            arquivoVoos << "," << p.getCPF();  // identificador único
        }

        arquivoVoos << '\n';
    }

    cout << "Dados salvos com sucesso.\n";
}

void Sistema::carregarDados() {
    // Aeronaves
    ifstream arquivoAeronaves("aeronaves.csv");
    string linha;
    while (getline(arquivoAeronaves, linha)) {
        try {
            aeronaves.push_back(Aeronave::fromCSV(linha));
        } catch (...) {}
    }

    // Pessoas
    ifstream arquivoPessoas("pessoas.csv");
    while (getline(arquivoPessoas, linha)) {
        if (linha.empty()) continue;
        if (linha[0] == 'P') {
            try {
                pilotos.push_back(Piloto::fromCSV(linha));
            } catch (...) {}
        } else if (linha[0] == 'X') {
            try {
                passageiros.push_back(Passageiro::fromCSV(linha));
            } catch (...) {}
        }
    }

    // Voos
    ifstream arquivoVoos("voos.csv");
    while (getline(arquivoVoos, linha)) {
        stringstream ss(linha);
        vector<string> campos;
        string campo;

        while (getline(ss, campo, ',')) {
            campos.push_back(campo);
        }

        if (campos.size() < 10) continue;

        // Buscar aeronave e pilotos por código/matrícula
        string codAeronave = campos[4];
        string mat1 = campos[5], mat2 = campos[6];

        Aeronave* aeronave = nullptr;
        Piloto* comandante = nullptr;
        Piloto* oficial = nullptr;

        for (auto& a : aeronaves)
            if (a.getCodigo() == codAeronave) aeronave = &a;

        for (auto& p : pilotos) {
            if (p.getMatricula() == mat1) comandante = &p;
            if (p.getMatricula() == mat2) oficial = &p;
        }

        if (!aeronave || !comandante || !oficial) continue;

        // Reconstrói voo
        Voo voo = Voo::fromCSV(linha, *aeronave, *comandante, *oficial);

        // Adiciona passageiros (a partir do índice 10)
        for (size_t i = 10; i < campos.size(); ++i) {
            for (const auto& pass : passageiros) {
                if (pass.getCPF() == campos[i]) {
                    voo.adicionarPassageiro(pass);
                    break;
                }
            }
        }

        voos.push_back(voo);
    }

    cout << "Dados carregados com sucesso.\n";
}
