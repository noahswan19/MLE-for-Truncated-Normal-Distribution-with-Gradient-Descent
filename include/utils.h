/**
 * @file utils.h
 * @brief Program configuration struct, random number generation, and I/O utilities
 *
 * Provides definition of struct to handle configuration for program execution along with declarations for
 * utilities to read in the JSON config file and write to csv. Includes Random namespace to aid in 
 * generating samples from truncated normal distribution.
 */
#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED

#include "truncated_normal.h"
#include <chrono>
#include <random>
#include <string_view>

/// Holds parameters for configuration of truncated normal distribution, generation of data, and MLE of parameters.
struct Config {
    double mu;              ///<Mean of truncated normal distribution.
    double sigma;           ///<Standard deviation of truncated normal distribution.
    double a;               ///<Lower truncation bound.
    double b;               ///<Upper truncation bound.
    int n;                  ///<Number of values to generate derived from the truncated normal distribution.
    double learning_rate;   ///<Step size for gradient descent.
    int num_iterations;     ///<Maximum number of iterations of gradient descent for MLE.
    bool use_log_sigma;     ///<Whether to use log(sigma) for MLE of parameters.
};

/// Utility function to print TruncNormDist to console.
/// 
/// @param dist Parameterized truncated normal distribution to print.
void print_truncated_normal_distribution(const TruncNormDist& dist);

/// Parse json config file into a Config struct.
/// 
/// @param filename File name of json config file.
/// @param directory File directory for json config file
///
/// @return Config struct storing information needed for truncated normal distribution and MLE.
/// @throw std::invalid_argument if path to file not found
Config parse_json_config (std::string_view filename = "config.json", std::string_view directory = "data");

/// Implementation of normal quantile function for generating data from truncated normal distribution.
/// 
/// Maps probabilities of a random variable to values of that variable.
/// @param p The probability to map to the random variable.
/// @param mu Mean of the normal distribution to use.
/// @param sigma Standard deviation of the normal distribution to use.
///
/// @return Returns the quantile value associated with the probability p.
double normal_quantile(double p, double mu, double sigma);

/// Generate random values from a truncated normal distribution.
/// 
/// @param n Number of values to generate.
/// @param dist Distribution from which to generate values.
///
/// @return Vector of generated values
std::vector<double> rtruncnorm(int n,const TruncNormDist& dist);

/// Write a vector of doubles to a csv file.
/// 
/// @param values Vector of values to be written into a single-column csv file.
/// @param column_name Column name in the first cell of the csv.
/// @param filename File name to write the data to.
/// @param directory Directory to write the file to.
///
/// @throw std::invalid_argument if path to file not found
void write_data_to_csv(const std::vector<double>& values,std::string_view column_name = "x",std::string_view filename = "output.csv", std::string_view directory = "data");

// This header-only Random namespace implements a self-seeding Mersenne Twister.
// Freely redistributable, courtesy of learncpp.com (https://www.learncpp.com/cpp-tutorial/global-random-numbers-random-h/)
namespace Random
{
    /// Generate a seeded Mersenne Twister engine.
	inline std::mt19937 generate()
	{
		std::random_device rd{};

		// Create seed_seq with clock and 7 random numbers from std::random_device
		std::seed_seq ss{
			static_cast<std::seed_seq::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()),
				rd(), rd(), rd(), rd(), rd(), rd(), rd() };

		return std::mt19937{ ss };
	}

    /// Global Mersenne Twister instance, seeded once.
	inline std::mt19937 mt{ generate() };

    /// Get a random real number uniformly distributed in [min, max).
    inline double get(double min, double max)
    {
        return std::uniform_real_distribution{min,max}(mt);
    }

}

#endif
