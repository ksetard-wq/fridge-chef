#pragma once
#include <string>

#include "domain/Favorites.hpp"
#include "domain/ShoppingList.hpp"

// Всё, что пользователь накопил: избранное и список покупок.
struct UserData {
    Favorites favorites;
    ShoppingList shopping;
};

std::string serializeUserData(const UserData& data);
UserData parseUserData(const std::string& jsonText);  // std::runtime_error при ошибке

// Нет файла - пустые данные. Битый файл - std::runtime_error.
UserData loadUserData(const std::string& path);
// Пишет через временный файл, чтобы не потерять данные при сбое.
void saveUserData(const std::string& path, const UserData& data);
