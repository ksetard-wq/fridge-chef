#include "matching/ScoredMatchStrategy.hpp"

double ScoredMatchStrategy::score(const MatchInfo& info) const {
    if (info.have.empty()) return 0.0;
    const double r = info.ratio();
    return r >= minRatio_ ? r : 0.0;
}
