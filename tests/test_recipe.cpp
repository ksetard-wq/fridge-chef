#include <doctest/doctest.h>

#include <memory>
#include <vector>

#include "domain/Fridge.hpp"
#include "domain/Recipe.hpp"

TEST_CASE("Наследники Recipe возвращают свою категорию (полиморфизм)") {
    std::vector<std::unique_ptr<Recipe>> v;
    v.push_back(std::make_unique<Soup>(1, "Борщ", std::vector<std::string>{"свёкла"}, std::vector<std::string>{}, 60));
    v.push_back(std::make_unique<Salad>(2, "Греческий", std::vector<std::string>{"огурцы"}, std::vector<std::string>{}, 10));
    v.push_back(std::make_unique<Dessert>(3, "Шарлотка", std::vector<std::string>{"яблоки"}, std::vector<std::string>{}, 50));
    CHECK(v[0]->category() == "soup");
    CHECK(v[1]->category() == "salad");
    CHECK(v[2]->categoryTitle() == "Десерт");
}

TEST_CASE("Recipe нормализует ингредиенты, но хранит исходные названия") {
    Soup r(1, "Суп", {"Помидоры", "Свёкла"}, {}, 30);
    CHECK(r.ingredients()[0] == "Помидоры");
    CHECK(r.normalizedIngredients()[0] == "помидор");
    CHECK(r.normalizedIngredients().size() == 2);
}

TEST_CASE("Fridge") {
    Fridge f({"Помидоры", "  яйца ", ""});
    CHECK(f.size() == 2);
    CHECK(f.has("помидор"));
    CHECK_FALSE(f.has("молок"));
    f.add("Помидор");  // дубликат
    CHECK(f.size() == 2);
}
