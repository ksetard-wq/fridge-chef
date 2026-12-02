#include <doctest/doctest.h>

#include "domain/Favorites.hpp"

TEST_CASE("Favorites: добавление и удаление") {
    Favorites f;
    CHECK(f.add(3));
    CHECK_FALSE(f.add(3));  // дубликат
    CHECK(f.add(1));
    CHECK(f.contains(1));
    CHECK(f.size() == 2);
    CHECK(f.remove(3));
    CHECK_FALSE(f.remove(3));
    CHECK_FALSE(f.contains(3));
}

TEST_CASE("Favorites: id отсортированы") {
    Favorites f;
    f.add(5);
    f.add(2);
    f.add(9);
    const std::vector<int> expected{2, 5, 9};
    CHECK(f.ids() == expected);
}
