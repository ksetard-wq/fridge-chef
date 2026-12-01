#include "matching/Strategies.hpp"

double ExactMatchStrategy::score(const MatchInfo& info) const {
    return (!info.have.empty() && info.missing.empty()) ? 1.0 : 0.0;
}

double PartialMatchStrategy::score(const MatchInfo& info) const {
    if (info.have.empty() || info.missing.size() > maxMissing_) return 0.0;
    return info.ratio();
}
