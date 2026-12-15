#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace bar {

template <typename T>
class Historico {
    static_assert(!std::is_pointer_v<T>, "Historico guarda valores, nao ponteiros emprestados");
    static_assert(std::is_copy_constructible_v<T>, "O evento deve poder ser copiado");

public:
    void registrar(T evento) { eventos_.push_back(std::move(evento)); }
    std::size_t tamanho() const noexcept { return eventos_.size(); }

    std::optional<T> ultimo() const {
        if (eventos_.empty()) return std::nullopt;
        return eventos_.back();
    }

    std::string resumo() const {
        if constexpr (std::is_arithmetic_v<T>) {
            T soma{};
            for (const T& evento : eventos_) soma += evento;
            return "soma=" + std::to_string(soma);
        } else {
            std::size_t letras = 0;
            for (const T& evento : eventos_) letras += evento.size();
            return std::to_string(eventos_.size()) + " registros, " + std::to_string(letras) +
                   " caracteres";
        }
    }

private:
    std::vector<T> eventos_;
};

}  // namespace bar
