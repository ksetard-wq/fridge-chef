#pragma once
#include <memory>
#include <vector>

// Шаблонное хранилище объектов любого типа T.
// Владеет объектами через unique_ptr, поэтому T может быть полиморфным.
template <typename T>
class Repository {
public:
    void add(std::unique_ptr<T> item) { items_.push_back(std::move(item)); }
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    const std::vector<std::unique_ptr<T>>& all() const { return items_; }

    // Первый элемент, удовлетворяющий предикату (или nullptr).
    template <typename Pred>
    const T* findIf(Pred pred) const {
        for (const auto& p : items_)
            if (pred(*p)) return p.get();
        return nullptr;
    }

    // Все элементы, удовлетворяющие предикату.
    template <typename Pred>
    std::vector<const T*> filter(Pred pred) const {
        std::vector<const T*> out;
        for (const auto& p : items_)
            if (pred(*p)) out.push_back(p.get());
        return out;
    }

private:
    std::vector<std::unique_ptr<T>> items_;
};
