#include <doctest/doctest.h>

#include "matching/Matcher.hpp"
#include "matching/StrategyFactory.hpp"
#include "matching/Strategies.hpp"
#include "storage/JsonLoader.hpp"

namespace {
Repository<Recipe> sample() {
    return parseRecipes(R"([
      {"id":1,"title":"Омлет","category":"breakfast","minutes":10,"ingredients":["яйца","молоко","соль"]},
      {"id":2,"title":"Яичница","category":"breakfast","minutes":5,"ingredients":["яйца","масло"]},
      {"id":3,"title":"Борщ","category":"soup","minutes":70,"ingredients":["свёкла","капуста","картофель","мясо"]}
    ])");
}
}  // namespace

TEST_CASE("analyze делит ингредиенты на есть/нет") {
    auto repo = sample();
    Fridge f({"яйца", "соль"});
    MatchInfo info = analyze(f, *repo.all()[0]);
    CHECK(info.have.size() == 2);
    REQUIRE(info.missing.size() == 1);
    CHECK(info.missing[0] == "молоко");
}

TEST_CASE("ExactMatchStrategy: только полное совпадение") {
    auto repo = sample();
    Fridge f({"яйца", "масло"});
    auto hits = search(f, repo, ExactMatchStrategy{});
    REQUIRE(hits.size() == 1);
    CHECK(hits[0].recipe->id() == 2);
}

TEST_CASE("PartialMatchStrategy: допускает недостающие и сортирует") {
    auto repo = sample();
    Fridge f({"яйца", "масло"});
    // допускаем 1 недостающий продукт: подходит только "Яичница"
    CHECK(search(f, repo, PartialMatchStrategy{1}).size() == 1);
    // допускаем 2: добавляется "Омлет" (есть 1 из 3), но он ниже в списке
    auto hits = search(f, repo, PartialMatchStrategy{2});
    REQUIRE(hits.size() == 2);
    CHECK(hits[0].recipe->id() == 2);
    CHECK(hits[1].recipe->id() == 1);
}

TEST_CASE("Пустой холодильник ничего не находит") {
    auto repo = sample();
    CHECK(search(Fridge{}, repo, PartialMatchStrategy{10}).empty());
}

TEST_CASE("Фильтр по категории") {
    auto repo = sample();
    Fridge f({"яйца", "соль", "молоко", "масло"});
    auto hits = search(f, repo, PartialMatchStrategy{5},
                       [](const Recipe& r) { return r.category() == "soup"; });
    CHECK(hits.empty());
}

TEST_CASE("Фабрика стратегий") {
    CHECK(makeStrategy("exact", 0)->name() == "exact");
    CHECK(makeStrategy("partial", 2)->name() == "partial");
    CHECK(makeStrategy("unknown", 0) == nullptr);
}
