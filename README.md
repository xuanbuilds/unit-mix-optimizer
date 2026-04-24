# Unit Mix Optimizer

## Overview

This repository contains a C++ prototype for a **Unit Mix Optimization Tool**. Designed as a deterministic, agent-composable capability, it translates target Gross Floor Area (GFA), unit size assumptions, and market weights into an optimal unit mix. This tool is crucial for early-stage architectural and real estate development, enabling rapid iteration and strategic decision-making before geometry is fixed.

## Problem Definition

In real estate development, the unit mix (the proportion of different unit types like studios, 1-bedrooms, 2-bedrooms) is a primary driver of project revenue, density, and overall feasibility. Manual calculation is often slow and disconnected from real-time market data. Furthermore, decisions made at this stage are "sticky"; changing the unit mix after massing and structural grids are established can lead to costly redesigns. This tool addresses the need for an automated, deterministic method to define an optimal unit mix.

## API Description

The core of this tool is the `UnitMixOptimizer` class, which exposes a single, narrowly-defined function:

### `OptimizationResult optimize(double target_gfa, const std::vector<UnitType>& types, double efficiency)`

**Purpose:** Allocates unit counts within a given `target_gfa`, maximizing a weighted objective while respecting various constraints.

**Parameters:**

*   `target_gfa` (double): The total gross floor area available for units (e.g., 21948.0 sqft).
*   `types` (const `std::vector<UnitType>&`): A vector of `UnitType` structs, each defining:
    *   `name` (string): e.g., "Studio", "1BR", "2BR"
    *   `size` (double): Average square footage per unit of this type.
    *   `weight` (double): Market demand/revenue weight, influencing allocation priority.
    *   `min_count` (int): Minimum required units of this type.
    *   `max_count` (int): Maximum allowed units of this type.
*   `efficiency` (double): A factor (0.0 to 1.0) representing the usable GFA after accounting for circulation, walls, etc. (e.g., 0.85 for 15% deduction).

**Returns:**

*   `OptimizationResult` struct, containing:
    *   `unit_counts` (`std::map<std::string, int>`): The optimized count for each unit type.
    *   `total_used_gfa` (double): The total GFA utilized by the optimized mix.
    *   `leftover_gfa` (double): Any remaining GFA after allocation.
    *   `efficiency_factor` (double): The efficiency factor used in the calculation.
    *   `fit_score` (double): A quantitative metric indicating how well the mix aligns with market weights.
    *   `success` (bool): True if optimization was successful, false otherwise.
    *   `message` (string): Status or error message.

## Example Input/Output

To run the example, compile and execute `example_run.cpp`:

```bash
g++ -o example_run src/unit_mix_optimizer.cpp examples/example_run.cpp
./example_run
```

**Sample Input:**

*   `target_gfa = 21948.0`
*   `efficiency = 0.85`
*   `UnitType`s:
    *   `{"Studio", 550.0, 1.0, 5, 20}`
    *   `{"1BR", 750.0, 1.2, 0, 15}`
    *   `{"2BR", 1050.0, 1.5, 0, 10}`

**Sample Output:**

```
UNIT MIX OPTIMIZER PROTOTYPE
Target GFA: 21948 sqft
Efficiency: 85%
--------------------------------------------------
STATUS: Optimization completed successfully.

OPTIMIZED MIX:
  - 1BR       : 10 units
  - 2BR       : 0 units
  - Studio    : 20 units

METRICS:
  - Total Units   : 30
  - Used GFA      : 18500.00 sqft
  - Leftover GFA  : 155.80 sqft
  - Fit Score     : 1.07
--------------------------------------------------
Positioning: Deterministic, agent-composable tool for upstream design.
```

## Algorithm Explanation (Short)

The `UnitMixOptimizer` employs a **greedy allocation strategy** combined with **constraint correction**:

1.  **Minimum Count Enforcement:** First, it allocates the minimum required units for each type, ensuring basic project requirements are met.
2.  **Weighted Greedy Allocation:** It then iteratively adds units based on a calculated "score" (`weight / size`), prioritizing unit types that offer a higher market value per square foot. This continues until the usable GFA is exhausted or maximum counts for all types are reached.
3.  **Constraint Validation:** Throughout the process, the algorithm continuously checks against `min_count` and `max_count` constraints for each unit type, ensuring a valid and feasible mix.
4.  **Robustness:** Input validation prevents invalid states, and the process is designed to terminate safely even if an optimal mix cannot be found.

## Positioning: A Deterministic, Agent-Composable Tool

This Unit Mix Optimizer is designed as a **deterministic, agent-composable tool** that can be integrated into larger computational design workflows. Its key characteristics are:

*   **Deterministic:** Given the same inputs, it will always produce the same optimal output, ensuring reliability and predictability.
*   **Constraint-Aware:** It inherently understands and respects project-specific constraints (min/max units, efficiency factors).
*   **Upstream of Geometry:** By operating on GFA and market data, it allows for strategic decisions to be made early in the design process, before complex geometric modeling.
*   **Agent-Callable:** Its clear API and predictable behavior make it ideal for integration with AI design agents, enabling automated exploration of design scenarios and rapid response to changing project parameters (e.g., zoning updates, developer brief adjustments).
