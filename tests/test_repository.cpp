#include <doctest/doctest.h>

#include <memory>
#include <string>

#include "domain/Recipe.hpp"
#include "storage/Repository.hpp"

TEST_CASE("Repository<int>: шаблон работает с любым типом") {
    Repository<int> r;
    r.add(std::make_unique<int>(5));
    r.add(std::make_unique<int>(12));
    CHECK(r.size() == 2);
    CHECK(*r.findIf([](int x) { return x > 10; }) == 12);
    CHECK(r.findIf([](int x) { return x > 100; }) == nullptr);
    CHECK(r.filter([](int x) { return x > 1; }).size() == 2);
}

TEST_CASE("Repository<Recipe>: хранит наследников") {
    Repository<Recipe> r;
    r.add(std::make_unique<Soup>(1, "Борщ", std::vector<std::string>{"свёкла"}, std::vector<std::string>{}, 60));
    r.add(std::make_unique<Salad>(2, "Греческий", std::vector<std::string>{"огурцы"}, std::vector<std::string>{}, 10));
    const Recipe* found = r.findIf([](const Recipe& x) { return x.id() == 2; });
    REQUIRE(found != nullptr);
    CHECK(found->category() == "salad");
    CHECK(r.filter([](const Recipe& x) { return x.minutes() < 30; }).size() == 1);
}
