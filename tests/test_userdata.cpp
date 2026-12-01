#include <doctest/doctest.h>

#include <filesystem>
#include <stdexcept>

#include "storage/UserDataStore.hpp"

TEST_CASE("UserData: сериализация туда и обратно") {
    UserData d;
    d.favorites.add(4);
    d.favorites.add(1);
    d.shopping.addAll({"молоко", "яйца"});
    d.shopping.toggleBought("яйца");

    UserData back = parseUserData(serializeUserData(d));
    const std::vector<int> expected{1, 4};
    CHECK(back.favorites.ids() == expected);
    REQUIRE(back.shopping.size() == 2);
    CHECK(back.shopping.items()[0].name == "молоко");
    CHECK_FALSE(back.shopping.items()[0].bought);
    CHECK(back.shopping.items()[1].bought);
}

TEST_CASE("UserData: пустой объект допустим, мусор - нет") {
    UserData d = parseUserData("{}");
    CHECK(d.favorites.size() == 0);
    CHECK(d.shopping.size() == 0);
    CHECK_THROWS_AS(parseUserData("не json"), std::runtime_error);
    CHECK_THROWS_AS(parseUserData("[]"), std::runtime_error);
    CHECK_THROWS_AS(parseUserData(R"({"shopping":[{"bought":true}]})"), std::runtime_error);
}

TEST_CASE("UserData: сохранение в файл и загрузка") {
    const auto dir = std::filesystem::temp_directory_path() / "fridge_chef_test";
    const std::string path = (dir / "userdata.json").string();
    std::filesystem::remove_all(dir);

    CHECK(loadUserData(path).shopping.size() == 0);  // файла нет - пустые данные

    UserData d;
    d.favorites.add(7);
    d.shopping.add("сыр");
    saveUserData(path, d);

    UserData back = loadUserData(path);
    CHECK(back.favorites.contains(7));
    CHECK(back.shopping.contains("сыр"));
    std::filesystem::remove_all(dir);
}
