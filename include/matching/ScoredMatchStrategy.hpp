#pragma once
#include "matching/MatchStrategy.hpp"

// Ранжирует по проценту совпадения, отбрасывая рецепты ниже порога.
class ScoredMatchStrategy : public MatchStrategy {
public:
    explicit ScoredMatchStrategy(double minRatio = 0.5) : minRatio_(minRatio) {}
    double score(const MatchInfo& info) const override;
    std::string name() const override { return "scored"; }
private:
    double minRatio_;
};
