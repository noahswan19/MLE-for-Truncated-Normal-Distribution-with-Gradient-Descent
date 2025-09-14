/**
 * @file utils.cpp
 * @brief Implementation of I/O utilities and truncated normal number generation
 *
 * Includes function definitions for I/O utilities along with definitions for functions
 * used to generate random data from a parameterized truncated normal distribution.
 */
#include "utils.h"
#include "truncated_normal.h"
#include <nlohmann/json.hpp>
#include <boost/math/special_functions/erf.hpp> 
#include <cmath>
#include <string_view>
#include <iostream>
#include <vector>
#include <ranges>
#include <fstream>
#include <filesystem>
#include <stdexcept>

void print_truncated_normal_distribution(const TruncNormDist& dist)
{
    std::cout << "a: " << dist.a() << ", b: " << dist.b() << "\nmu: " << dist.mu() << ", sigma: " << dist.sigma() << '\n';
};

Config parse_json_config (std::string_view filename, std::string_view directory)
{
    std::filesystem::path filepath {std::filesystem::path(directory) / filename};
    std::ifstream file {filepath};
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open config file: " + filepath.string());
    }

    nlohmann::json j;
    file >> j;

    Config cfg;
    cfg.mu = j.value("mu", 5.0); // default values
    cfg.sigma = j.value("sigma", 2.0);
    cfg.a = j.value("a", 0.0);
    cfg.b = j.value("b", 10.0);
    cfg.n = j.value("n", 10000); 
    cfg.learning_rate = j.value("learning_rate", 1e-6);
    cfg.num_iterations = j.value("num_iterations", 20000);
    cfg.use_log_sigma = j.value("use_log_sigma", true);

    return cfg;
}

double normal_quantile(double p, double mu, double sigma)
{
    return mu + sigma*sqrt(2.0)*boost::math::erf_inv(2.0*p-1);
}

std::vector<double> rtruncnorm(int n,const TruncNormDist& dist)
{
    // generate uniform set of values from CDF
    double lower_bound { 
        (1.0/2.0)*(1 + erf(
            (dist.a()-dist.mu())/(dist.sigma()*sqrt(2))
        ))
    };

    double upper_bound {
        (1.0/2.0)*(1 + erf(
            (dist.b()-dist.mu())/(dist.sigma()*sqrt(2))
        ))
    };

    std::vector<double> values {}; 
    values.reserve(n);
    for (int i {0}; i < n; ++i)
    {
        // call `get` from Random.h and assign to e since using reference, use emplace_back since just copying into the vector
        values.emplace_back(Random::get(lower_bound,upper_bound));
    }

    // map probability values from cdf to values from a truncated normal distribution using normal quantile function (inverse CDF)
    std::ranges::transform(
        values,
        std::begin(values),
        [&dist](double p)
        {
            return normal_quantile(p,dist.mu(),dist.sigma());
        }
    );

    return values;
}

void write_data_to_csv(const std::vector<double>& values,std::string_view column_name,std::string_view filename, std::string_view directory)
{
    std::filesystem::path filepath {std::filesystem::path(directory) / filename};
    std::ofstream file {filepath};
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file for writing: " + filepath.string());
    }
    file << column_name << '\n';
    for (double v : values) {
        file << v << '\n';  
    }
    file.close();
}


