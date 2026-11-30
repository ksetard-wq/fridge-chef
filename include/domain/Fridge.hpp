#pragma once
#include <string>
#include <unordered_set>
#include <vector>

// Содержимое холодильника пользователя (набор нормализованных названий).
class Fridge {
public:
    Fridge() = default;
    explicit Fridge(const std::vector<std::string>& rawItems);

    void add(const std::string& rawName);
    bool has(const std::string& normalizedName) const;
    std::size_t size() const { return items_.size(); }
    const std::unordered_set<std::string>& items() const { return items_; }

private:
    std::unordered_set<std::string> items_;
};
