#include <doctest/doctest.h>

#include "domain/ShoppingList.hpp"

TEST_CASE("ShoppingList: добавление и дубликаты по нормализованному имени") {
    ShoppingList s;
    CHECK(s.add("Помидоры"));
    CHECK_FALSE(s.add("помидор"));   // тот же продукт
    CHECK_FALSE(s.add("   "));       // пусто
    CHECK(s.add("  молоко "));
    REQUIRE(s.size() == 2);
    CHECK(s.items()[1].name == "молоко");  // пробелы по краям убраны
}

TEST_CASE("ShoppingList: addAll считает только новые") {
    ShoppingList s;
    s.add("яйца");
    CHECK(s.addAll({"Яйцо", "масло", "соль", "масло"}) == 2);
    CHECK(s.size() == 3);
}

TEST_CASE("ShoppingList: отметка купленного и очистка") {
    ShoppingList s;
    s.addAll({"яйца", "масло", "соль"});
    CHECK(s.toggleBought("Масло"));
    CHECK(s.items()[1].bought);
    CHECK(s.toggleBought("масло"));  // снова не куплено
    CHECK_FALSE(s.items()[1].bought);
    CHECK_FALSE(s.toggleBought("сахар"));

    s.toggleBought("яйца");
    s.toggleBought("соль");
    CHECK(s.clearBought() == 2);
    REQUIRE(s.size() == 1);
    CHECK(s.items()[0].name == "масло");
}

TEST_CASE("ShoppingList: remove и clear") {
    ShoppingList s;
    s.addAll({"яйца", "масло"});
    CHECK(s.remove("ЯЙЦО"));
    CHECK_FALSE(s.remove("яйца"));
    CHECK(s.contains("масло"));
    s.clear();
    CHECK(s.size() == 0);
}
