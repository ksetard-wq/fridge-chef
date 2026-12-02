#pragma once
#include <string>
#include <vector>

struct ShoppingItem {
    std::string name;
    bool bought = false;
};

// Список покупок. Дубликаты определяются по нормализованному названию:
// "Помидоры" и "помидор" - один и тот же пункт.
class ShoppingList {
public:
    bool add(const std::string& name, bool bought = false);  // false: пусто или уже есть
    std::size_t addAll(const std::vector<std::string>& names);  // сколько реально добавлено
    bool remove(const std::string& name);
    bool toggleBought(const std::string& name);  // false, если пункта нет
    std::size_t clearBought();                   // удаляет купленные, возвращает сколько
    void clear() { items_.clear(); }
    bool contains(const std::string& name) const;

    std::size_t size() const { return items_.size(); }
    const std::vector<ShoppingItem>& items() const { return items_; }

private:
    std::vector<ShoppingItem>::iterator find(const std::string& name);
    std::vector<ShoppingItem> items_;
};
