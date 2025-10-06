#ifndef PESSOA_H
#define PESSOA_H

#include <string>

// Classe base
class Pessoa {
protected:
    std::string nome;

public:
    Pessoa(std::string nome);
    virtual ~Pessoa() {}

    std::string getNome() const;
    void setNome(const std::string& nome);

    virtual std::string toCSV() const = 0; // polimórfico
};

// Piloto herda Pessoa
class Piloto : public Pessoa {
private:
    std::string matricula;
    std::string breve;
    int horasVoo;

public:
    Piloto(std::string nome, std::string matricula, std::string breve, int horasVoo);

    std::string getMatricula() const;
    std::string getBreve() const;
    int getHorasVoo() const;

    void setBreve(const std::string& breve);
    void setHorasVoo(int horas);

    std::string toCSV() const override;
    static Piloto fromCSV(const std::string& linha);
};

// Passageiro herda Pessoa
class Passageiro : public Pessoa {
private:
    std::string cpf;
    std::string numeroBilhete;

public:
    Passageiro(std::string nome, std::string cpf, std::string numeroBilhete);

    std::string getCPF() const;
    std::string getNumeroBilhete() const;

    void setCPF(const std::string& cpf);
    void setNumeroBilhete(const std::string& numeroBilhete);

    std::string toCSV() const override;
    static Passageiro fromCSV(const std::string& linha);
};

#endif
