#ifndef UNIT_MIX_OPTIMIZER_H
#define UNIT_MIX_OPTIMIZER_H

#include <string>
#include <vector>
#include <map>
#include <stdexcept>

/**
 * @brief Represents a specific unit type with its characteristics and constraints.
 */
struct UnitType {
    std::string name;
    double size;        // Average square footage
    double weight;      // Market demand/revenue weight
    int min_count;      // Minimum required units of this type
    int max_count;      // Maximum allowed units of this type
};

/**
 * @brief Contains the results of the optimization process.
 */
struct OptimizationResult {
    std::map<std::string, int> unit_counts;
    double total_used_gfa;
    double leftover_gfa;
    double efficiency_factor;
    double fit_score;   // Quantitative metric of how well the mix meets market weights
    bool success;
    std::string message;
};

/**
 * @brief Core logic for optimizing unit distribution within a target GFA.
 */
class UnitMixOptimizer {
public:
    /**
     * @brief Optimizes the unit mix based on target GFA and constraints.
     * 
     * @param target_gfa The total gross floor area available.
     * @param types A vector of available unit types and their constraints.
     * @param efficiency The efficiency factor (e.g., 0.85 for 15% circulation).
     * @return OptimizationResult The resulting unit mix and metrics.
     */
    OptimizationResult optimize(double target_gfa, const std::vector<UnitType>& types, double efficiency);

private:
    /**
     * @brief Validates input parameters to prevent invalid states.
     */
    void validate_inputs(double target_gfa, const std::vector<UnitType>& types, double efficiency);

    /**
     * @brief Calculates the fit score based on market weights.
     */
    double calculate_fit_score(const std::map<std::string, int>& mix, const std::vector<UnitType>& types);
};

#endif // UNIT_MIX_OPTIMIZER_H
