#include <doctest/doctest.h>

#include <set>
#include <string>

#include "storage/JsonLoader.hpp"

TEST_CASE("data/recipes.json: корректная база рецептов") {
    auto repo = loadRecipes(std::string(FRIDGE_DATA_DIR) + "/recipes.json");
    CHECK(repo.size() >= 15);

    std::set<int> ids;
    for (const auto& r : repo.all()) {
        CHECK_MESSAGE(ids.insert(r->id()).second, "повторяющийся id: ", r->id());
        CHECK_MESSAGE(!r->title().empty(), "пустое название, id=", r->id());
        CHECK_MESSAGE(r->ingredients().size() >= 2, "мало ингредиентов: ", r->title());
        CHECK_MESSAGE(!r->steps().empty(), "нет шагов: ", r->title());
        CHECK_MESSAGE(r->minutes() > 0, "нет времени: ", r->title());
    }
}
