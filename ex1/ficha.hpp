#pragma once
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <sstream>

// Hierarquia de exceções
class locadora_error : public std::runtime_error {
public:
    explicit locadora_error(const std::string& msg)
        : std::runtime_error{"[locadora] " + msg} {}
};

class campo_error : public locadora_error {
public:
    explicit campo_error(const std::string& campo)
        : locadora_error{"campo nao encontrado: " + campo} {}
};

class tipo_error : public locadora_error {
public:
    explicit tipo_error(const std::string& campo)
        : locadora_error{"valor nao e inteiro: " + campo} {}
};

class ficha {
    std::unordered_map<std::string, std::string> dados_;
public:
    // Carrega pares campo=valor de uma string multi-linha
    explicit ficha(const std::string& conteudo) {
        std::istringstream iss(conteudo);
        std::string linha;
        while (std::getline(iss, linha)) {
            auto pos = linha.find('=');
            if (pos != std::string::npos) {
                std::string campo = linha.substr(0, pos);
                std::string valor = linha.substr(pos + 1);
                dados_[campo] = valor;
            }
        }
    }

    // Lança campo_error se o campo não existir
    std::string ler(const std::string& campo) const {
        auto it = dados_.find(campo);
        if (it == dados_.end()) {
            throw campo_error(campo);
        }
        return it->second;
    }

    // Lança campo_error ou tipo_error conforme o caso
    int ler_int(const std::string& campo) const {
        std::string valor = ler(campo); // lança campo_error se não existir
        try {
            return std::stoi(valor);
        } catch (const std::invalid_argument&) {
            throw tipo_error(campo);
        }
    }

    // Versões seguras — nunca lançam
    std::optional<std::string> ler_seguro(const std::string& campo)
        const noexcept {
        auto it = dados_.find(campo);
        if (it == dados_.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    std::optional<int> ler_int_seguro(const std::string& campo)
        const noexcept {
        auto it = dados_.find(campo);
        if (it == dados_.end()) {
            return std::nullopt;
        }
        try {
            return std::stoi(it->second);
        } catch (...) {
            return std::nullopt;
        }
    }
};
