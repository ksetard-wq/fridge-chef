#include "server/UserRoutes.hpp"

#include <iostream>

#include <httplib.h>
#include <nlohmann/json.hpp>

using nlohmann::json;

namespace {

void send(httplib::Response& res, const json& body, int status = 200) {
    res.status = status;
    res.set_content(body.dump(), "application/json; charset=utf-8");
}

void fail(httplib::Response& res, int status, const std::string& message) {
    send(res, {{"error", message}}, status);
}

json favoritesJson(const Favorites& f) { return {{"ids", f.ids()}}; }

json shoppingJson(const ShoppingList& s) {
    json arr = json::array();
    for (const auto& it : s.items()) arr.push_back({{"name", it.name}, {"bought", it.bought}});
    return {{"count", s.size()}, {"items", arr}};
}

bool parseId(const std::string& s, int& id) {
    if (s.empty() || s.size() > 9) return false;
    id = std::stoi(s);
    return true;
}

// Разбирает тело запроса как JSON-объект; при ошибке отвечает 400 и возвращает false.
bool readObject(const httplib::Request& req, httplib::Response& res, json& out) {
    out = json::parse(req.body, nullptr, false);
    if (out.is_discarded() || !out.is_object()) {
        fail(res, 400, "Ожидается JSON-объект");
        return false;
    }
    return true;
}

}  // namespace

UserState::UserState(std::string filePath) : path(std::move(filePath)) {
    try {
        data = loadUserData(path);
    } catch (const std::exception& e) {
        std::cerr << "Данные пользователя не загружены (" << e.what() << "), начинаем с пустых\n";
    }
}

void UserState::save() {
    try {
        saveUserData(path, data);
    } catch (const std::exception& e) {
        std::cerr << "Не удалось сохранить данные пользователя: " << e.what() << "\n";
    }
}

void registerUserRoutes(httplib::Server& svr, const Repository<Recipe>& recipes, UserState& user) {
    // ---------- Избранное ----------
    svr.Get("/api/favorites", [&](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(user.mutex);
        send(res, favoritesJson(user.data.favorites));
    });

    svr.Post(R"(/api/favorites/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = 0;
        if (!parseId(req.matches[1].str(), id) ||
            !recipes.findIf([id](const Recipe& r) { return r.id() == id; }))
            return fail(res, 404, "Рецепт не найден");
        std::lock_guard<std::mutex> lock(user.mutex);
        user.data.favorites.add(id);
        user.save();
        send(res, favoritesJson(user.data.favorites));
    });

    svr.Delete(R"(/api/favorites/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = 0;
        if (!parseId(req.matches[1].str(), id)) return fail(res, 404, "Рецепт не найден");
        std::lock_guard<std::mutex> lock(user.mutex);
        user.data.favorites.remove(id);
        user.save();
        send(res, favoritesJson(user.data.favorites));
    });

    // ---------- Список покупок ----------
    svr.Get("/api/shopping", [&](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(user.mutex);
        send(res, shoppingJson(user.data.shopping));
    });

    // Тело: {"items": ["молоко", "яйца"]}
    svr.Post("/api/shopping", [&](const httplib::Request& req, httplib::Response& res) {
        json body;
        if (!readObject(req, res, body)) return;
        try {
            if (!body.contains("items") || !body["items"].is_array())
                return fail(res, 400, "Ожидается массив items");
            std::vector<std::string> names;
            for (const auto& x : body["items"])
                if (x.is_string()) names.push_back(x.get<std::string>());
            std::lock_guard<std::mutex> lock(user.mutex);
            user.data.shopping.addAll(names);
            user.save();
            send(res, shoppingJson(user.data.shopping));
        } catch (const json::exception&) {
            fail(res, 400, "Неверный формат запроса");
        }
    });

    // Тело: {"name": "молоко"}
    svr.Post("/api/shopping/toggle", [&](const httplib::Request& req, httplib::Response& res) {
        json body;
        if (!readObject(req, res, body)) return;
        if (!body.value("name", json()).is_string()) return fail(res, 400, "Ожидается строка name");
        std::lock_guard<std::mutex> lock(user.mutex);
        if (!user.data.shopping.toggleBought(body["name"].get<std::string>()))
            return fail(res, 404, "Такого пункта нет в списке");
        user.save();
        send(res, shoppingJson(user.data.shopping));
    });

    svr.Post("/api/shopping/remove", [&](const httplib::Request& req, httplib::Response& res) {
        json body;
        if (!readObject(req, res, body)) return;
        if (!body.value("name", json()).is_string()) return fail(res, 400, "Ожидается строка name");
        std::lock_guard<std::mutex> lock(user.mutex);
        if (!user.data.shopping.remove(body["name"].get<std::string>()))
            return fail(res, 404, "Такого пункта нет в списке");
        user.save();
        send(res, shoppingJson(user.data.shopping));
    });

    // Тело: {"onlyBought": true} - убрать только купленное, иначе очистить всё
    svr.Post("/api/shopping/clear", [&](const httplib::Request& req, httplib::Response& res) {
        json body = json::parse(req.body.empty() ? "{}" : req.body, nullptr, false);
        const bool onlyBought = body.is_object() && body.value("onlyBought", false);
        std::lock_guard<std::mutex> lock(user.mutex);
        if (onlyBought) user.data.shopping.clearBought();
        else user.data.shopping.clear();
        user.save();
        send(res, shoppingJson(user.data.shopping));
    });
}
