#pragma once
#include <set>
#include <vector>

// Избранные рецепты (по id). std::set держит id уникальными и отсортированными.
class Favorites {
public:
    bool add(int recipeId);        // false, если уже в избранном
    bool remove(int recipeId);     // false, если не было в избранном
    bool contains(int recipeId) const { return ids_.count(recipeId) > 0; }
    std::size_t size() const { return ids_.size(); }
    std::vector<int> ids() const { return {ids_.begin(), ids_.end()}; }

private:
    std::set<int> ids_;
};
