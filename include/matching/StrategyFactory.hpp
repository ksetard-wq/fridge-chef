#pragma once
#include <memory>
#include <string>

#include "matching/MatchStrategy.hpp"

// Создаёт стратегию по имени: "exact", "partial", "scored".
// Для неизвестного имени возвращает nullptr.
std::unique_ptr<MatchStrategy> makeStrategy(const std::string& name, std::size_t maxMissing);
