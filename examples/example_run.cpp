#include "../src/unit_mix_optimizer.h"
#include <iostream>
#include <iomanip>

void print_separator() {
    std::cout << std::string(50, '-') << std::endl;
}

int main() {
    // 1. Define Target GFA (e.g., from a zoning envelope)
    double target_gfa = 21948.0;
    double efficiency = 0.85; // 15% for circulation/walls

    // 2. Define Unit Type Library (Market Data + Assumptions)
    std::vector<UnitType> library = {
        {"Studio", 550.0, 1.0, 5, 20},  // Min 5, Max 20
        {"1BR",    750.0, 1.2, 0, 15},  // High demand
        {"2BR",    1050.0, 1.5, 0, 10}  // Premium units
    };

    // 3. Initialize and Run Optimizer
    UnitMixOptimizer optimizer;
    OptimizationResult result = optimizer.optimize(target_gfa, library, efficiency);

    // 4. Output Results
    std::cout << "\nUNIT MIX OPTIMIZER PROTOTYPE" << std::endl;
    std::cout << "Target GFA: " << target_gfa << " sqft" << std::endl;
    std::cout << "Efficiency: " << (efficiency * 100) << "%" << std::endl;
    print_separator();

    if (result.success) {
        std::cout << "STATUS: " << result.message << std::endl;
        std::cout << "\nOPTIMIZED MIX:" << std::endl;
        
        int total_units = 0;
        for (const auto& pair : result.unit_counts) {
            std::cout << "  - " << std::left << std::setw(10) << pair.first 
                      << ": " << pair.second << " units" << std::endl;
            total_units += pair.second;
        }

        std::cout << "\nMETRICS:" << std::endl;
        std::cout << "  - Total Units   : " << total_units << std::endl;
        std::cout << "  - Used GFA      : " << std::fixed << std::setprecision(2) << result.total_used_gfa << " sqft" << std::endl;
        std::cout << "  - Leftover GFA  : " << result.leftover_gfa << " sqft" << std::endl;
        std::cout << "  - Fit Score     : " << result.fit_score << std::endl;
    } else {
        std::cout << "ERROR: " << result.message << std::endl;
    }

    print_separator();
    std::cout << "Positioning: Deterministic, agent-composable tool for upstream design." << std::endl;

    return 0;
}
