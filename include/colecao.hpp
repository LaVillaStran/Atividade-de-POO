#pragma once
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace bar {

template <typename T>
class Colecao : private std::vector<std::unique_ptr<T>> {
    static_assert(std::has_virtual_destructor_v<T>,
                  "Colecao<T>: a base polimorfica precisa de destrutor virtual");
    using Base = std::vector<std::unique_ptr<T>>;

public:
    using typename Base::const_iterator;
    using Base::empty;
    using Base::size;

    const_iterator begin() const noexcept { return Base::cbegin(); }
    const_iterator end() const noexcept { return Base::cend(); }

protected:
    void inserir(std::unique_ptr<T> item) {
        if (item) Base::push_back(std::move(item));
    }
};

}  // namespace bar
