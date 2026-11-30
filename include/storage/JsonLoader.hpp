#pragma once
#include <string>

#include "domain/Recipe.hpp"
#include "storage/Repository.hpp"

// Разбор JSON-текста в репозиторий рецептов. Бросает std::runtime_error при ошибке.
Repository<Recipe> parseRecipes(const std::string& jsonText);
// То же, но читает файл.
Repository<Recipe> loadRecipes(const std::string& path);
