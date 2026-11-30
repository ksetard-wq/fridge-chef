#include "storage/JsonLoader.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace {
std::unique_ptr<Recipe> makeRecipe(const std::string& category, int id, std::string title,
                                   std::vector<std::string> ing, std::vector<std::string> steps,
                                   int minutes) {
    if (category == "soup")      return std::make_unique<Soup>(id, title, ing, steps, minutes);
    if (category == "salad")     return std::make_unique<Salad>(id, title, ing, steps, minutes);
    if (category == "breakfast") return std::make_unique<Breakfast>(id, title, ing, steps, minutes);
    if (category == "dessert")   return std::make_unique<Dessert>(id, title, ing, steps, minutes);
    return std::make_unique<MainDish>(id, title, ing, steps, minutes);
}
}  // namespace

Repository<Recipe> parseRecipes(const std::string& jsonText) {
    using nlohmann::json;
    json root = json::parse(jsonText, nullptr, false);
    if (root.is_discarded() || !root.is_array())
        throw std::runtime_error("recipes: ожидался JSON-массив");

    Repository<Recipe> repo;
    try {
        for (const auto& r : root) {
            repo.add(makeRecipe(r.value("category", "main"), r.at("id").get<int>(),
                                r.at("title").get<std::string>(),
                                r.at("ingredients").get<std::vector<std::string>>(),
                                r.value("steps", std::vector<std::string>{}),
                                r.value("minutes", 0)));
        }
    } catch (const json::exception& e) {
        throw std::runtime_error(std::string("recipes: неверный формат: ") + e.what());
    }
    return repo;
}

Repository<Recipe> loadRecipes(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Не удалось открыть файл: " + path);
    std::stringstream ss;
    ss << in.rdbuf();
    return parseRecipes(ss.str());
}
