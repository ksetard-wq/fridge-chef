#include "domain/Recipe.hpp"

#include <algorithm>
#include <iterator>

#include "domain/Text.hpp"

Recipe::Recipe(int id, std::string title, std::vector<std::string> ingredients,
               std::vector<std::string> steps, int minutes)
    : id_(id), title_(std::move(title)), ingredients_(std::move(ingredients)),
      steps_(std::move(steps)), minutes_(minutes) {
    std::transform(ingredients_.begin(), ingredients_.end(), std::back_inserter(normalized_),
                   [](const std::string& s) { return text::normalize(s); });
}
