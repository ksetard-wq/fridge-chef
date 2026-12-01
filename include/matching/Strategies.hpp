#pragma once
#include "matching/MatchStrategy.hpp"

// Подходят только рецепты, у которых есть ВСЕ продукты.
class ExactMatchStrategy : public MatchStrategy {
public:
    double score(const MatchInfo& info) const override;
    std::string name() const override { return "exact"; }
};

// Допускает не больше N недостающих продуктов.
class PartialMatchStrategy : public MatchStrategy {
public:
    explicit PartialMatchStrategy(std::size_t maxMissing) : maxMissing_(maxMissing) {}
    double score(const MatchInfo& info) const override;
    std::string name() const override { return "partial"; }
private:
    std::size_t maxMissing_;
};
