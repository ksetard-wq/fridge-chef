#include <doctest/doctest.h>

#include <stdexcept>

#include "storage/JsonLoader.hpp"

TEST_CASE("parseRecipes создаёт нужные классы по category") {
    auto repo = parseRecipes(R"([
      {"id":1,"title":"Борщ","category":"soup","minutes":60,"ingredients":["свёкла"],"steps":["сварить"]},
      {"id":2,"title":"Шарлотка","category":"dessert","ingredients":["яблоки"]}
    ])");
    REQUIRE(repo.size() == 2);
    CHECK(repo.all()[0]->category() == "soup");
    CHECK(repo.all()[1]->category() == "dessert");
    CHECK(repo.all()[1]->minutes() == 0);
}

TEST_CASE("parseRecipes: ошибки") {
    CHECK_THROWS_AS(parseRecipes("не json"), std::runtime_error);
    CHECK_THROWS_AS(parseRecipes("{}"), std::runtime_error);
    CHECK_THROWS_AS(parseRecipes(R"([{"title":"без id","ingredients":[]}])"), std::runtime_error);
}

TEST_CASE("loadRecipes: несуществующий файл") {
    CHECK_THROWS_AS(loadRecipes("no/such/file.json"), std::runtime_error);
}
