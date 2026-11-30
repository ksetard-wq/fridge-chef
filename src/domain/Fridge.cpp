#include "domain/Fridge.hpp"

#include "domain/Text.hpp"

Fridge::Fridge(const std::vector<std::string>& rawItems) {
    for (const auto& s : rawItems) add(s);
}

void Fridge::add(const std::string& rawName) {
    std::string n = text::normalize(rawName);
    if (!n.empty()) items_.insert(std::move(n));
}

bool Fridge::has(const std::string& normalizedName) const {
    return items_.count(normalizedName) > 0;
}
