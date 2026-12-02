#pragma once
#include <mutex>
#include <string>

#include "domain/Recipe.hpp"
#include "storage/Repository.hpp"
#include "storage/UserDataStore.hpp"

namespace httplib { class Server; }

// Данные пользователя + защита от одновременных запросов + сохранение в файл.
struct UserState {
    explicit UserState(std::string filePath);
    void save();  // не бросает исключений: ошибка пишется в stderr

    std::mutex mutex;
    std::string path;
    UserData data;
};

// Подключает эндпоинты избранного и списка покупок.
void registerUserRoutes(httplib::Server& svr, const Repository<Recipe>& recipes, UserState& user);
