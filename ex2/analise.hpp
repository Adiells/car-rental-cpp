#pragma once
#include <vector>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <stdexcept>

using saldo_t = std::vector<float>;

// 1. maior_movimento: retorna o valor de maior magnitude
float maior_movimento(const saldo_t& s) {
    auto it = std::max_element(s.begin(), s.end(),
        [](float a, float b) { return std::abs(a) < std::abs(b); });
    return *it;
}

// 2. giro_medio: media do movimento absoluto → soma(|v|)/n
float giro_medio(const saldo_t& s) {
    float soma = std::accumulate(s.begin(), s.end(), 0.0f,
        [](float acc, float v) { return acc + std::abs(v); });
    return soma / static_cast<float>(s.size());
}

// 3. normalizar: divide todos os saldos pelo pico (maior magnitude)
saldo_t normalizar(const saldo_t& s) {
    float pico = std::abs(maior_movimento(s));
    if (pico == 0.0f) throw std::domain_error("pico == 0");
    saldo_t resultado(s.size());
    std::transform(s.begin(), s.end(), resultado.begin(),
        [pico](float v) { return v / pico; });
    return resultado;
}

// 4. dias_intensos: retorna os saldos com |v| > limite
saldo_t dias_intensos(const saldo_t& s, float limite = 10.0f) {
    saldo_t resultado;
    std::copy_if(s.begin(), s.end(), std::back_inserter(resultado),
        [limite](float v) { return std::abs(v) > limite; });
    return resultado;
}

// 5. inversoes: conta quantas vezes o saldo muda de sinal
int inversoes(const saldo_t& s) {
    std::vector<float> produtos(s.size() - 1);
    std::transform(s.begin() + 1, s.end(), s.begin(), produtos.begin(),
        [](float a, float b) { return a * b; });
    return static_cast<int>(std::count_if(produtos.begin(), produtos.end(),
        [](float v) { return v < 0; }));
}
