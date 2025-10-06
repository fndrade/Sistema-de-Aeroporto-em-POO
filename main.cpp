#include "Sistema.h"
#include <iostream>

int main() {
    Sistema sistema;
    sistema.carregarDados();

    int opcao;
    do {
        // Menu resumido
        std::cout << "====== SISTEMA DE CONTROLE DE VOOS ======\n";
        std::cout << "1. Cadastrar aeronave\n";
        std::cout << "2. Cadastrar piloto\n";
        std::cout << "3. Cadastrar passageiro\n";
        std::cout << "4. Criar voo\n";
        std::cout << "5. Embarcar passageiro em voo\n";
        std::cout << "6. Listar voos\n";
        std::cout << "7. Listar passageiros de um voo\n";
        std::cout << "8. Gerar relatorios e estatisticas\n";
        std::cout << "9. Salvar dados e sair\n";
        std::cout << "Escolha uma opcao: ";
        std::cin >> opcao;

        switch(opcao) {
            case 1: sistema.cadastrarAeronave(); break;
            case 2: sistema.cadastrarPiloto(); break;
            case 3: sistema.cadastrarPassageiro(); break;
            case 4: sistema.criarVoo(); break;
            case 5: sistema.embarcarPassageiroEmVoo(); break;
            case 6: sistema.listarVoos(); break;
            case 7: sistema.listarPassageirosDeVoo(); break;
            case 8: sistema.gerarRelatoriosEstatisticas(); break;
            case 9: sistema.salvarDados(); break;
            default: std::cout << "Opcao invalida!\n";
        }
    } while(opcao != 9);

    return 0;
}
