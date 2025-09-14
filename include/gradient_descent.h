/**
 * @file gradient_descent.h
 * @brief Declaration for MLE function using gradient descent.
 *
 * Provides function declaration and documentation for function to
 * get estimate truncated normal distribution parameters with MLE.
 */
#ifndef GRADIENT_DESCENT_H_INCLUDED
#define GRADIENT_DESCENT_H_INCLUDED

#include "truncated_normal.h"
#include <vector>

/// Estimate the truncated normal distribution parameters using gradient descent assuming some truncated range.
///
/// Updates mu and sigma (or log(sigma)) simultaneously via gradient descent using the negative log likelihood function.
/// @param obs Vector of observed values.
/// @param a Lower truncation bound.
/// @param b Upper truncation bound.
/// @param learning_rate Gradient descent step size.
/// @param num_iterations Number of iterations to run.
/// @param use_log_sigma If true, optimize log(sigma) instead of sigma for numerical stability.
/// @param early_stopping_rounds The number of rounds of iterations to stop after if no improvement in negative log likelihood.
///
/// @return Estimated truncated normal distribution parameters (a, b, mu, sigma).
TruncNormDist get_mle_dist(const std::vector<double>& obs, double a, double b, double learning_rate = 1e-6, int num_iterations = 20000,bool use_log_sigma = true, int early_stopping_rounds = 25);

#endif
