#pragma once
#include <unordered_map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>

class veiculo_duplicado : public std::runtime_error {
public:
    explicit veiculo_duplicado(const std::string& placa)
        : std::runtime_error{"veiculo ja registrado: " + placa} {}
};

class frota {
    std::unordered_map<std::string, float> veiculos_;
public:
    // Registra veículo — lança veiculo_duplicado se placa já existe
    void registrar(const std::string& placa, float diaria) {
        if (veiculos_.count(placa)) {
            throw veiculo_duplicado(placa);
        }
        veiculos_[placa] = diaria;
    }

    // Busca pela placa — retorna nullopt se não encontrado
    std::optional<float> buscar(const std::string& placa) const noexcept {
        auto it = veiculos_.find(placa);
        if (it == veiculos_.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    // Remove veículo — retorna true se existia, false caso contrário
    bool remover(const std::string& placa) {
        return veiculos_.erase(placa) > 0;
    }

    // Retorna os N veículos com maior diária (placa + diária),
    // ordenados do maior para o menor.
    std::vector<std::pair<std::string,float>>
    top_n(std::size_t n) const {
        std::vector<std::pair<std::string,float>> v(veiculos_.begin(), veiculos_.end());
        if (n > v.size()) n = v.size();
        std::partial_sort(v.begin(), v.begin() + static_cast<long>(n), v.end(),
            [](const auto& a, const auto& b) { return a.second > b.second; });
        v.resize(n);
        return v;
    }

    std::size_t tamanho() const noexcept { return veiculos_.size(); }
};
