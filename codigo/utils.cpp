#ifndef UTILS_H
#define UTILS_H

#include <fstream>
#include <unistd.h> 
#include <cstdint>

size_t getMemoryUsageKB()
{
    std::ifstream statm("/proc/self/statm");
    size_t pages = 0;
    statm >> pages;   // primeira coluna = total program size
    return pages * getpagesize() / 1024; // retorna em KB
}

static inline uint32_t hashCPF(const std::string &cpf)
{
    // Usa apenas os 7 primeiros dígitos
    uint32_t acc = 0;

    // Converte manualmente para inteiro
    // cpf[0..6]
    for (int i = 0; i < 7; i++)
    {
        acc = acc * 10 + (cpf[i] - '0');
    }

    // Mistura rápida (xorshift + multiplicação leve)
    acc ^= acc >> 13;
    acc *= 0x9e3779b1;  // constante barata e boa pra espalhamento
    acc ^= acc >> 11;

    return acc;
}

#endif
