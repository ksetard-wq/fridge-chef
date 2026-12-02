#include "domain/Favorites.hpp"

bool Favorites::add(int recipeId) { return ids_.insert(recipeId).second; }
bool Favorites::remove(int recipeId) { return ids_.erase(recipeId) > 0; }
