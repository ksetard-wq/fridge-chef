#pragma once
#include <string>
#include <vector>

// Базовый (абстрактный) класс рецепта. Наследники задают категорию блюда
// через виртуальные методы - это и есть полиморфизм.
class Recipe {
public:
    Recipe(int id, std::string title, std::vector<std::string> ingredients,
           std::vector<std::string> steps, int minutes);
    virtual ~Recipe() = default;

    virtual std::string category() const = 0;       // ключ: "soup", "salad"...
    virtual std::string categoryTitle() const = 0;  // для людей: "Суп"

    int id() const { return id_; }
    const std::string& title() const { return title_; }
    int minutes() const { return minutes_; }
    const std::vector<std::string>& ingredients() const { return ingredients_; }
    const std::vector<std::string>& normalizedIngredients() const { return normalized_; }
    const std::vector<std::string>& steps() const { return steps_; }

private:
    int id_;
    std::string title_;
    std::vector<std::string> ingredients_;  // как написано в рецепте
    std::vector<std::string> normalized_;   // для сравнения с холодильником
    std::vector<std::string> steps_;
    int minutes_;
};

class Soup : public Recipe {
public:
    using Recipe::Recipe;
    std::string category() const override { return "soup"; }
    std::string categoryTitle() const override { return "Суп"; }
};

class Salad : public Recipe {
public:
    using Recipe::Recipe;
    std::string category() const override { return "salad"; }
    std::string categoryTitle() const override { return "Салат"; }
};

class MainDish : public Recipe {
public:
    using Recipe::Recipe;
    std::string category() const override { return "main"; }
    std::string categoryTitle() const override { return "Основное блюдо"; }
};

class Breakfast : public Recipe {
public:
    using Recipe::Recipe;
    std::string category() const override { return "breakfast"; }
    std::string categoryTitle() const override { return "Завтрак"; }
};

class Dessert : public Recipe {
public:
    using Recipe::Recipe;
    std::string category() const override { return "dessert"; }
    std::string categoryTitle() const override { return "Десерт"; }
};
