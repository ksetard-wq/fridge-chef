#pragma once
#include <string>

#include "domain/Recipe.hpp"
#include "storage/Repository.hpp"

// HTTP-сервер: REST API + раздача статических файлов из webDir.
class RecipeServer {
public:
    RecipeServer(Repository<Recipe> recipes, std::string webDir,
                 std::string userDataPath = "data/userdata.json");
    bool listen(const std::string& host, int port);

private:
    Repository<Recipe> recipes_;
    std::string webDir_;
    std::string userDataPath_;
};
