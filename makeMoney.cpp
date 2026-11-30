#include <iostream>
#include <vector>
#include <chrono>
#include <climits>
#include <iomanip>


// BY AYETOLOU Cynthia ans ABIONA Boluwatife



// Use integer cents to eliminate floating-point precision issues (e.g. 500 = 5.00 EUR)
const std::vector<int> ORDERED_COINS   = {500, 200, 100, 50, 20, 10, 5};
const std::vector<int> UNORDERED_COINS = {10, 500, 5, 100, 20, 200, 50};

// ============================================================================
// PART A: GREEDY MAKE-MONEY ALGORITHM (Ordered vs Unordered & Linear Complexity)
// ============================================================================

/**
 * Greedy change-making algorithm.
 * Selects locally optimal choice (largest fitting coin count) at each index.
 * Optimal occurrences of coins from row 0 to i-1 have already been decided.
 * Exit Condition: m == 0 (exact change made) OR i >= coins.size() (no more coins).
 */
void greedy_make_change(int amount, const std::vector<int>& coins, bool verbose = true) {
    int m = amount;
    int total_coins = 0;

    for (size_t i = 0; i < coins.size() && m > 0; ++i) {
        // Compute the maximum number of current coins that fit into remaining amount
        int count = m / coins[i];
        if (count > 0) {
            total_coins += count;
            m %= coins[i]; // Remainder becomes new target
            if (verbose) {
                std::cout << count << "x(" << coins[i] / 100.0 << "e) ";
            }
        }
    }

    if (verbose) {
        if (m == 0) {
            std::cout << "-> Total: " << total_coins << " coins\n";
        } else {
            std::cout << "-> Failed: remaining " << m / 100.0 << "e cannot be returned\n";
        }
    }
}

// ============================================================================
// PART B: RECURSIVE ENUMERATION (Exponential Complexity)
// ============================================================================

long long total_good_solutions = 0;

/**
 * Recursive backtracking enumeration.
 * Generates all valid combinations totaling exactly the requested amount.
 * At level i, current_sol holds coin choices for indices 0 to i-1.
 * We branch across all possible counts j from max_count down to 0.
 */
void recursive_all_solutions(const std::vector<int>& coins, int m, size_t i, 
                             std::vector<int>& current_sol, bool print_sols) {
    // Stop condition 1: target reached exactly
    if (m == 0) {
        total_good_solutions++;
        if (print_sols) {
            std::cout << "Solution: ";
            for (size_t k = 0; k < current_sol.size(); ++k) {
                if (current_sol[k] > 0) {
                    std::cout << current_sol[k] << "x(" << coins[k] / 100.0 << "e) ";
                }
            }
            std::cout << "\n";
        }
        return;
    }

    // Stop condition 2: no more coin denominations available
    if (i >= coins.size()) {
        return;
    }

    // Explore every candidate count j for coin type i
    int max_coins = m / coins[i];
    for (int j = max_coins; j >= 0; --j) {
        current_sol.push_back(j);                                                  // Add choice (FIFO push)
        recursive_all_solutions(coins, m - j * coins[i], i + 1, current_sol, print_sols); // Recurse
        current_sol.pop_back();                                                    // Backtrack (subtract last element)
    }
}

// ============================================================================
// PART C: OBJECTIVE FUNCTION MINIMIZE COINS + CUT (Branch and Bound)
// ============================================================================

int best_nb_coins = INT_MAX;
std::vector<int> best_solution;

/**
 * Recursive change-making with pruning (Cut and Price).
 * Minimizes total coin count and cuts any branch exceeding current best.
 * 
 * Cut Rule:
 * If current accumulated coin count >= best_nb_coins, prune immediately.
 */
void recursive_with_cut(const std::vector<int>& coins, int m, size_t i, 
                        std::vector<int>& current_sol, int current_coins, bool verbose) {
    // Cut / Pruning condition: can never improve the best known solution
    if (current_coins >= best_nb_coins) {
        return;
    }

    // Stop condition 1: found a feasible solution that strictly improves the best
    if (m == 0) {
        best_nb_coins = current_coins;
        best_solution = current_sol;
        if (verbose) {
            std::cout << "Improvement found -> " << best_nb_coins << " coins: ";
            for (size_t k = 0; k < best_solution.size(); ++k) {
                if (best_solution[k] > 0) {
                    std::cout << best_solution[k] << "x(" << coins[k] / 100.0 << "e) ";
                }
            }
            std::cout << "\n";
        }
        return;
    }

    // Stop condition 2: out of denominations
    if (i >= coins.size()) {
        return;
    }

    // Branching in descending order gives tight upper bounds early
    int max_coins = m / coins[i];
    for (int j = max_coins; j >= 0; --j) {
        current_sol.push_back(j);
        recursive_with_cut(coins, m - j * coins[i], i + 1, current_sol, current_coins + j, verbose);
        current_sol.pop_back();
    }
}

// ============================================================================
// MAIN EXECUTION AND BENCHMARKS
// ============================================================================

int main() {
    int amount_cents = 1235; // 12.35 euros represented as 1235 cents

    // ------------------------------------------------------------------------
    // PART A: GREEDY ALGORITHM DEMONSTRATION
    // ------------------------------------------------------------------------
    std::cout << "GREEDY ALGORITHM\n";
    std::cout << "1. Ordered coin list (12.35e): ";
    greedy_make_change(amount_cents, ORDERED_COINS);

    std::cout << "2. Unordered coin list (12.35e): ";
    greedy_make_change(amount_cents, UNORDERED_COINS);

    // Benchmarking linear complexity O(N) over varying amounts (M)
    std::cout << "\nBenchmarking Greedy Linear Complexity O(N):\n";
    for (int test_amount : {1235, 123500, 12350000}) {
        auto t1 = std::chrono::high_resolution_clock::now();
        greedy_make_change(test_amount, ORDERED_COINS, false); // Disable print overhead
        auto t2 = std::chrono::high_resolution_clock::now();
        long long duration = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count();
        std::cout << "Amount: " << std::fixed << std::setprecision(2) 
                  << test_amount / 100.0 << "e -> Execution time: " << duration << " ns\n";
    }

    // ------------------------------------------------------------------------
    // PART B: RECURSIVE ALL SOLUTIONS (Exponential Complexity)
    // ------------------------------------------------------------------------
    std::cout << "\nRECURSIVE ALL SOLUTIONS (EXPONENTIAL)\n";
    std::vector<int> working_path;
    total_good_solutions = 0;

    auto tb1 = std::chrono::high_resolution_clock::now();
    // Exclude print statements during measurement to reflect pure computational complexity
    recursive_all_solutions(ORDERED_COINS, amount_cents, 0, working_path, false);
    auto tb2 = std::chrono::high_resolution_clock::now();
    long long duration_all = std::chrono::duration_cast<std::chrono::microseconds>(tb2 - tb1).count();

    std::cout << "Total exact combinations found: " << total_good_solutions << "\n";
    std::cout << "Search time (pure computation): " << duration_all << " us\n";

    // ------------------------------------------------------------------------
    // PART C: OBJECTIVE-DRIVEN RECURSION WITH CUT & PRICE
    // ------------------------------------------------------------------------
    std::cout << "\n=== PART C: RECURSIVE WITH CUT (MINIMIZE COIN COUNT) ===\n";
    working_path.clear();
    best_nb_coins = INT_MAX;
    recursive_with_cut(ORDERED_COINS, amount_cents, 0, working_path, 0, true);
    std::cout << "Final optimal coin count: " << best_nb_coins << " coins\n\n";

    // ------------------------------------------------------------------------
    // COUNTEREXAMPLE : L = {5, 2, 1.5}, M = 9.5
    // ------------------------------------------------------------------------
    std::cout << "=== COUNTEREXAMPLE TEST : L={5, 2, 1.5}, M=9.5 ===\n";
    std::vector<int> counter_coins = {500, 200, 150};
    int counter_amount = 950;

    std::cout << "Greedy approach: ";
    greedy_make_change(counter_amount, counter_coins);

    working_path.clear();
    best_nb_coins = INT_MAX;
    recursive_with_cut(counter_coins, counter_amount, 0, working_path, 0, false);
    std::cout << "Recursive with cut approach: " << best_nb_coins << " coins (";
    for (size_t k = 0; k < best_solution.size(); ++k) {
        if (best_solution[k] > 0) {
            std::cout << best_solution[k] << "x(" << counter_coins[k] / 100.0 << "e) ";
        }
    }
    std::cout << ")\n";

    return 0;
}