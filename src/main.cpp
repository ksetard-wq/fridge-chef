#include <cstdlib>
#include <iostream>

#include "server/Server.hpp"
#include "storage/JsonLoader.hpp"

int main(int argc, char** argv) {
    const int port = argc > 1 ? std::atoi(argv[1]) : 8080;
    try {
        auto recipes = loadRecipes("data/recipes.json");
        std::cout << "Загружено рецептов: " << recipes.size() << "\n";
        RecipeServer server(std::move(recipes), "web");
        return server.listen("127.0.0.1", port) ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
}
