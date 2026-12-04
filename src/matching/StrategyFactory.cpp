#include "matching/StrategyFactory.hpp"
#include "matching/ScoredMatchStrategy.hpp"
#include "matching/Strategies.hpp"

std::unique_ptr<MatchStrategy> makeStrategy(const std::string& name, std::size_t maxMissing) {
    if (name == "exact") return std::make_unique<ExactMatchStrategy>();
    if (name == "partial") return std::make_unique<PartialMatchStrategy>(maxMissing);
    if (name == "scored") return std::make_unique<ScoredMatchStrategy>();
    return nullptr;
}
