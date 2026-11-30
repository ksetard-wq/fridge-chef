#include "server/Server.hpp"

#include <algorithm>
#include <iostream>

#include <httplib.h>
#include <nlohmann/json.hpp>

#include "domain/Fridge.hpp"
#include "matching/Matcher.hpp"
#include "matching/StrategyFactory.hpp"
#include "server/UserRoutes.hpp"  // [DAY5]

using nlohmann::json;

namespace {

json recipeToJson(const Recipe& r) {
    return {{"id", r.id()},
            {"title", r.title()},
            {"category", r.category()},
            {"categoryTitle", r.categoryTitle()},
            {"minutes", r.minutes()},
            {"ingredients", r.ingredients()},
            {"steps", r.steps()}};
}

void sendJson(httplib::Response& res, const json& body, int status = 200) {
    res.status = status;
    res.set_content(body.dump(), "application/json; charset=utf-8");
}

void sendError(httplib::Response& res, int status, const std::string& message) {
    sendJson(res, {{"error", message}}, status);
}

}  // namespace

RecipeServer::RecipeServer(Repository<Recipe> recipes, std::string webDir, std::string userDataPath)
    : recipes_(std::move(recipes)), webDir_(std::move(webDir)), userDataPath_(std::move(userDataPath)) {}

bool RecipeServer::listen(const std::string& host, int port) {
    httplib::Server svr;

    // GET /api/recipes - все рецепты
    svr.Get("/api/recipes", [this](const httplib::Request&, httplib::Response& res) {
        json arr = json::array();
        for (const auto& r : recipes_.all()) arr.push_back(recipeToJson(*r));
        sendJson(res, arr);
    });

    // GET /api/recipes/:id - один рецепт
    svr.Get(R"(/api/recipes/(\d+))", [this](const httplib::Request& req, httplib::Response& res) {
        const int id = std::stoi(req.matches[1]);
        const Recipe* r = recipes_.findIf([id](const Recipe& x) { return x.id() == id; });
        if (!r) return sendError(res, 404, "Рецепт не найден");
        sendJson(res, recipeToJson(*r));
    });

    // POST /api/search - подбор рецептов по продуктам
    svr.Post("/api/search", [this](const httplib::Request& req, httplib::Response& res) {
        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.contains("ingredients") || !body["ingredients"].is_array())
            return sendError(res, 400, "Ожидается JSON с массивом ingredients");
        try {
            Fridge fridge;
            for (const auto& item : body["ingredients"])
                if (item.is_string()) fridge.add(item.get<std::string>());

            const std::string strategyName = body.value("strategy", "partial");
            const int maxMissing = std::max(0, body.value("maxMissing", 2));
            auto strategy = makeStrategy(strategyName, static_cast<std::size_t>(maxMissing));
            if (!strategy) return sendError(res, 400, "Неизвестная стратегия: " + strategyName);

            // [DAY4] фильтры по категории и времени приготовления
            const std::string category = body.value("category", "");
            const int maxMinutes = body.value("maxMinutes", 0);
            auto filter = [&](const Recipe& r) {
                if (!category.empty() && r.category() != category) return false;
                if (maxMinutes > 0 && r.minutes() > maxMinutes) return false;
                return true;
            };

            json result = json::array();
            for (const auto& hit : search(fridge, recipes_, *strategy, filter)) {
                json item = recipeToJson(*hit.recipe);
                item["score"] = hit.score;
                item["have"] = hit.info.have;
                item["missing"] = hit.info.missing;
                result.push_back(std::move(item));
            }
            sendJson(res, {{"strategy", strategy->name()}, {"count", result.size()}, {"results", result}});
        } catch (const json::exception&) {
            sendError(res, 400, "Неверный тип одного из полей запроса");
        }
    });

    // GET /api/categories - список категорий для фильтра  [DAY4]
    svr.Get("/api/categories", [this](const httplib::Request&, httplib::Response& res) {
        json cats = json::object();
        for (const auto& r : recipes_.all()) cats[r->category()] = r->categoryTitle();
        sendJson(res, cats);
    });

    UserState user(userDataPath_);                  // [DAY5] избранное и список покупок
    registerUserRoutes(svr, recipes_, user);        // [DAY5]

    if (!svr.set_mount_point("/", webDir_)) {
        std::cerr << "Папка web не найдена: " << webDir_ << "\n";
        return false;
    }
    std::cout << "Сервер запущен: http://" << host << ":" << port << "\n";
    return svr.listen(host, port);
}
