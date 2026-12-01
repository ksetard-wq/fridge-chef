#include "matching/Matcher.hpp"

#include <algorithm>

MatchInfo analyze(const Fridge& fridge, const Recipe& recipe) {
    MatchInfo info;
    const auto& names = recipe.ingredients();
    const auto& norm = recipe.normalizedIngredients();
    for (std::size_t i = 0; i < norm.size(); ++i)
        (fridge.has(norm[i]) ? info.have : info.missing).push_back(names[i]);
    return info;
}

std::vector<SearchHit> search(const Fridge& fridge, const Repository<Recipe>& repo,
                              const MatchStrategy& strategy,
                              std::function<bool(const Recipe&)> filter) {
    std::vector<SearchHit> hits;
    for (const auto& r : repo.all()) {
        if (filter && !filter(*r)) continue;
        MatchInfo info = analyze(fridge, *r);
        double s = strategy.score(info);
        if (s > 0.0) hits.push_back({r.get(), s, std::move(info)});
    }
    std::stable_sort(hits.begin(), hits.end(), [](const SearchHit& a, const SearchHit& b) {
        if (a.score != b.score) return a.score > b.score;
        if (a.info.missing.size() != b.info.missing.size())
            return a.info.missing.size() < b.info.missing.size();
        return a.recipe->minutes() < b.recipe->minutes();
    });
    return hits;
}
