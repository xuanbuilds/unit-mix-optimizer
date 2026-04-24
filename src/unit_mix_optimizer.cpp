#include "unit_mix_optimizer.h"
#include <algorithm>
#include <limits>
#include <cmath>

void UnitMixOptimizer::validate_inputs(double target_gfa, const std::vector<UnitType>& types, double efficiency) {
    if (target_gfa <= 0) throw std::invalid_argument("Target GFA must be positive.");
    if (efficiency <= 0 || efficiency > 1.0) throw std::invalid_argument("Efficiency must be between 0 and 1.");
    if (types.empty()) throw std::invalid_argument("Unit type library cannot be empty.");
    
    for (const auto& t : types) {
        if (t.size <= 0) throw std::invalid_argument("Unit size must be positive: " + t.name);
        if (t.min_count < 0 || t.max_count < t.min_count) {
            throw std::invalid_argument("Invalid min/max counts for: " + t.name);
        }
    }
}

OptimizationResult UnitMixOptimizer::optimize(double target_gfa, const std::vector<UnitType>& types, double efficiency) {
    OptimizationResult result;
    result.efficiency_factor = efficiency;
    result.success = false;

    try {
        validate_inputs(target_gfa, types, efficiency);
    } catch (const std::exception& e) {
        result.message = e.what();
        return result;
    }

    double usable_gfa = target_gfa * efficiency;
    double remaining = usable_gfa;
    std::map<std::string, int> mix;

    // Step 1: Enforce minimum counts (Mandatory Allocation)
    for (const auto& t : types) {
        if (t.min_count > 0) {
            mix[t.name] = t.min_count;
            remaining -= t.size * t.min_count;
        } else {
            mix[t.name] = 0;
        }
    }

    if (remaining < 0) {
        result.message = "Target GFA insufficient to meet minimum unit counts.";
        return result;
    }

    // Step 2: Greedy allocation based on weighted score (weight / size)
    while (true) {
        std::string best_type = "";
        double best_score = -std::numeric_limits<double>::max();

        for (const auto& t : types) {
            // Check if we can fit another unit of this type
            if (remaining < t.size) continue;
            if (mix[t.name] >= t.max_count) continue;

            // Scoring logic: higher weight and smaller size are prioritized
            double score = t.weight / t.size;

            if (score > best_score) {
                best_score = score;
                best_type = t.name;
            }
        }

        // Exit if no more units can be added
        if (best_type == "") break;

        mix[best_type]++;
        for (const auto& t : types) {
            if (t.name == best_type) {
                remaining -= t.size;
                break;
            }
        }
    }

    // Step 3: Finalize results
    result.unit_counts = mix;
    result.total_used_gfa = usable_gfa - remaining;
    result.leftover_gfa = remaining;
    result.fit_score = calculate_fit_score(mix, types);
    result.success = true;
    result.message = "Optimization completed successfully.";

    return result;
}

double UnitMixOptimizer::calculate_fit_score(const std::map<std::string, int>& mix, const std::vector<UnitType>& types) {
    double total_weighted_value = 0;
    int total_units = 0;

    for (const auto& t : types) {
        int count = mix.at(t.name);
        total_weighted_value += count * t.weight;
        total_units += count;
    }

    return (total_units > 0) ? (total_weighted_value / total_units) : 0;
}
