#include <iostream>
#include <string>

class Usuario{
    private:
        std::string cpf;
        std::string name;
        int entradas = 0;
    public:
        Usuario() = default;
        Usuario(std::string cpf, std::string name){ //construtor
            this->cpf = cpf;
            this->name = name;
        };
        void print() const{
            std::cout << "CPF: " << cpf << " | Nome: " << name << " | Entradas: " << entradas << std::endl;
        };
        void registrarEntrada(){
            entradas++;
            std::cout << "Entrada registrada para " << name << "." << std::endl;
        }
        //getters
        const std::string& getCpf() const {return cpf;}
        const std::string& getNome() const {return name;}
        const int getEntradas() const {return entradas;}

};
