#include <doctest/doctest.h>

#include "matching/Matcher.hpp"
#include "matching/ScoredMatchStrategy.hpp"
#include "matching/StrategyFactory.hpp"
#include "storage/JsonLoader.hpp"

TEST_CASE("ScoredMatchStrategy: ранжирование по проценту") {
    auto repo = parseRecipes(R"([
      {"id":1,"title":"A","ingredients":["яйца","молоко","соль","масло"]},
      {"id":2,"title":"B","ingredients":["яйца","молоко"]},
      {"id":3,"title":"C","ingredients":["рис","лук","мясо","морковь"]}
    ])");
    Fridge f({"яйца", "молоко", "соль"});
    auto hits = search(f, repo, ScoredMatchStrategy{0.5});
    REQUIRE(hits.size() == 2);
    CHECK(hits[0].recipe->id() == 2);
    CHECK(hits[0].score == doctest::Approx(1.0));
    CHECK(hits[1].score == doctest::Approx(0.75));
    CHECK(hits[1].info.missing.size() == 1);
}

TEST_CASE("Фабрика создаёт scored") {
    CHECK(makeStrategy("scored", 0)->name() == "scored");
}
