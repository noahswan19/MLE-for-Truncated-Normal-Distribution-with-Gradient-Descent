/**
 * @file main.cpp
 * @brief Script to execute number generation and MLE of parameters.
 *
 * Reads in configuration from config.json, generates data based on config,
 * estimates parameters for data using gradient descent, and writes data to csv.
 */
#include "truncated_normal.h"
#include "gradient_descent.h"
#include "utils.h"
#include <iostream>
#include <vector>

int main()
{

    // directories configured for usage with cmake
    Config distribution_config {parse_json_config("config.json","../data")};

    TruncNormDist trunc_normal_dist {distribution_config.a, distribution_config.b, distribution_config.mu, distribution_config.sigma};
    std::cout << "The parameters for the truncated normal distribution are set at:" << '\n';
    print_truncated_normal_distribution(trunc_normal_dist);

    std::cout << "Generating data...\n";
    std::vector generated_data {rtruncnorm(distribution_config.n,trunc_normal_dist)};

    std::cout << "Fitting MLE estimates using gradient descent...\n"; 
    TruncNormDist derived_dist {
        get_mle_dist(
            generated_data,
            trunc_normal_dist.a(),
            trunc_normal_dist.b(),
            distribution_config.learning_rate,
            distribution_config.num_iterations,
            distribution_config.use_log_sigma
        )
    };
    std::cout << "MLE-estimated parameters for generated data:\n";
    print_truncated_normal_distribution(derived_dist);

    // directories configured for usage with cmake
    std::cout << "Writing to csv...";
    write_data_to_csv(generated_data,"x","output.csv","../data");

    return 0;
}
