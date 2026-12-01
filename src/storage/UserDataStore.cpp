#include "storage/UserDataStore.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

using nlohmann::json;

std::string serializeUserData(const UserData& data) {
    json items = json::array();
    for (const auto& it : data.shopping.items())
        items.push_back({{"name", it.name}, {"bought", it.bought}});
    json root = {{"favorites", data.favorites.ids()}, {"shopping", items}};
    return root.dump(2);
}

UserData parseUserData(const std::string& jsonText) {
    json root = json::parse(jsonText, nullptr, false);
    if (root.is_discarded() || !root.is_object())
        throw std::runtime_error("userdata: ожидался JSON-объект");
    UserData data;
    try {
        for (const auto& id : root.value("favorites", json::array()))
            data.favorites.add(id.get<int>());
        for (const auto& it : root.value("shopping", json::array()))
            data.shopping.add(it.at("name").get<std::string>(), it.value("bought", false));
    } catch (const json::exception& e) {
        throw std::runtime_error(std::string("userdata: неверный формат: ") + e.what());
    }
    return data;
}

UserData loadUserData(const std::string& path) {
    if (!std::filesystem::exists(path)) return {};
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Не удалось открыть файл: " + path);
    std::stringstream ss;
    ss << in.rdbuf();
    return parseUserData(ss.str());
}

void saveUserData(const std::string& path, const UserData& data) {
    const std::filesystem::path p(path);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
    const std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) throw std::runtime_error("Не удалось записать файл: " + tmp);
        out << serializeUserData(data);
    }
    std::filesystem::rename(tmp, path);
}
