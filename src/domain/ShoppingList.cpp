#include "domain/ShoppingList.hpp"

#include <algorithm>

#include "domain/Text.hpp"

namespace {
std::string trim(const std::string& s) {
    const char* ws = " \t\r\n";
    const auto b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    return s.substr(b, s.find_last_not_of(ws) - b + 1);
}
}  // namespace

std::vector<ShoppingItem>::iterator ShoppingList::find(const std::string& name) {
    const std::string key = text::normalize(name);
    return std::find_if(items_.begin(), items_.end(), [&](const ShoppingItem& it) {
        return text::normalize(it.name) == key;
    });
}

bool ShoppingList::add(const std::string& name, bool bought) {
    const std::string clean = trim(name);
    if (text::normalize(clean).empty() || find(clean) != items_.end()) return false;
    items_.push_back({clean, bought});
    return true;
}

std::size_t ShoppingList::addAll(const std::vector<std::string>& names) {
    std::size_t added = 0;
    for (const auto& n : names) added += add(n) ? 1 : 0;
    return added;
}

bool ShoppingList::remove(const std::string& name) {
    auto it = find(name);
    if (it == items_.end()) return false;
    items_.erase(it);
    return true;
}

bool ShoppingList::toggleBought(const std::string& name) {
    auto it = find(name);
    if (it == items_.end()) return false;
    it->bought = !it->bought;
    return true;
}

std::size_t ShoppingList::clearBought() {
    const auto before = items_.size();
    items_.erase(std::remove_if(items_.begin(), items_.end(),
                                [](const ShoppingItem& i) { return i.bought; }),
                 items_.end());
    return before - items_.size();
}

bool ShoppingList::contains(const std::string& name) const {
    return const_cast<ShoppingList*>(this)->find(name) != items_.end();
}
