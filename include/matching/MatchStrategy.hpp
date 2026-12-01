#pragma once
#include <memory>
#include <string>
#include <vector>

// Результат сравнения одного рецепта с холодильником.
struct MatchInfo {
    std::vector<std::string> have;     // есть в холодильнике
    std::vector<std::string> missing;  // нужно докупить
    double ratio() const {
        const auto total = have.size() + missing.size();
        return total == 0 ? 0.0 : static_cast<double>(have.size()) / total;
    }
};

// Интерфейс стратегии подбора. Возвращает оценку 0..1; 0 = рецепт не подходит.
class MatchStrategy {
public:
    virtual ~MatchStrategy() = default;
    virtual double score(const MatchInfo& info) const = 0;
    virtual std::string name() const = 0;
};
