#include <unordered_map>
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>
#include <chrono>
#include <random>

#include "usuario.cpp"

using namespace std::chrono;
using namespace std;

void lerArquivo(const std::string &arquivo, unordered_map<string, Usuario> &umap){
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

        umap.emplace(cpf, Usuario(cpf, nome));
        count++;
    }

    cout << count << " usuários lidos." << endl;

}

vector<string> gerarVetorAuxiliar(const unordered_map<string, Usuario>& mapa) {

    cout << "gerando lista auxiliar" << endl;
    vector<string> aux;
    aux.reserve(mapa.size());  // evita realocações

    for (const auto& p : mapa){
        aux.push_back(p.first);
    }

    return aux;
}

void registrarEntradasAleatorias(unordered_map<string, Usuario>& umap, const vector<string>& cpfs, int count) {
    if (umap.empty()) return;
    if (cpfs.empty()) return;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, cpfs.size() - 1);

    for (int i = 0; i < count; i++) {
        const string& cpf = cpfs[dist(gen)];
        umap.at(cpf).registrarEntrada();
    }
}

int main(){

    auto inicio = high_resolution_clock::now();
    unordered_map<string, Usuario> usuarios;
    lerArquivo("input.txt", usuarios);
    auto fim = high_resolution_clock::now();
    auto tempo = duration_cast<microseconds>(fim - inicio).count();
    cout << "Tempo de leitura: " << tempo << " us\n";

    int opcao = -1;

    vector<string> cpfs = gerarVetorAuxiliar(usuarios);
}
