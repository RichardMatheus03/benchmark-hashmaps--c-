#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>
#include <chrono>
#include <random>

#include "usuario.cpp"
#include "utils.cpp"
#include "hash_maps.cpp"

using namespace std::chrono;
using namespace std;


void lerArquivo(const std::string &arquivo, OpenAddressingHashMap<std::string, Usuario> &umap){
    std::vector<Usuario> usuarios;
    std::ifstream file(arquivo);
    int count = 0;

    if (!file.is_open()) {
        std::cerr << "Erro ao abrir arquivo: " << arquivo << std::endl;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (line.size() < 11) continue;  // linha inválida

        std::string cpf  = line.substr(0, 11);   // primeiros 11 chars (10 dígitos + espaço)
        std::string nome = line.substr(12);      // pula o espaço

        // Remover possíveis espaços extras
        if (!nome.empty() && nome[0] == ' ')
            nome.erase(0, nome.find_first_not_of(' '));

        umap.insert(cpf, Usuario(cpf, nome));
        count++;
    }

    cout << count << " usuários lidos." << endl;

}

// Usage example
int main()
{

    cout << "Open adress hash map teste" << endl;
    cout << "Agora usando hash específico para cpf" << endl;

    OpenAddressingHashMap<std::string, Usuario> map;

    // Medir memória antes
    size_t mem_before = getMemoryUsageKB();

    // Medir tempo
    auto start = std::chrono::high_resolution_clock::now();

    lerArquivo("input.txt", map);

    auto end = std::chrono::high_resolution_clock::now();

    // Memória depois
    size_t mem_after = getMemoryUsageKB();

    // Tempo total
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "Tempo lerArquivo(): " << duration.count() << " us" << std::endl;
    std::cout << "Memória usada durante execucao: " 
              << (mem_after - mem_before) << " KB" << std::endl;

    return 0;
}
