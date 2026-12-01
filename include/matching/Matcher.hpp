#pragma once
#include <functional>
#include <vector>

#include "domain/Fridge.hpp"
#include "domain/Recipe.hpp"
#include "matching/MatchStrategy.hpp"
#include "storage/Repository.hpp"

struct SearchHit {
    const Recipe* recipe;
    double score;
    MatchInfo info;
};

// Разбивает ингредиенты рецепта на "есть" и "не хватает".
MatchInfo analyze(const Fridge& fridge, const Recipe& recipe);

// Подбирает рецепты: оценка стратегии > 0, сортировка по убыванию оценки.
// filter - необязательное дополнительное условие (категория, время и т.п.).
std::vector<SearchHit> search(const Fridge& fridge, const Repository<Recipe>& repo,
                              const MatchStrategy& strategy,
                              std::function<bool(const Recipe&)> filter = nullptr);
