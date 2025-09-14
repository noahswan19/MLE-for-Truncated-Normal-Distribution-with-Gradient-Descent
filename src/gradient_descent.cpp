/**
 * @file gradient_descent.cpp
 * @brief Implementation of MLE via gradient descent
 *
 * Includes function to estimate parameters of truncated normal distribution using gradient descent
 * optimizing mu and sigma (or log(sigma)).
 */
#include "gradient_descent.h"
#include "truncated_normal.h"
#include <cmath>
#include <vector>
#include <iterator> // for std::ssize
#include <algorithm> // for max, min
#include <iostream>

TruncNormDist get_mle_dist(const std::vector<double>& obs, double a, double b, double learning_rate, int num_iterations,bool use_log_sigma,int early_stopping_rounds)
{
    double mu {0};
    double sigma {exp(1)}; // arbitrary starting point for standard deviation
    double log_sigma {1};
    double n {static_cast<double>(std::ssize(obs))};
    for(double e:obs)
    {
        mu+=e;
    }
    mu/=n; // starting value for mu at sample average

    // update mu and sigma simultaneously, so need to store old values for gradient calculations
    double mu_old {};
    double sigma_old {};
    double log_sigma_old {};

    int best_round {0}; // track best round for early stopping
    double best_ll {get_neg_ll(obs,{a,b,mu,sigma})};
    double curr_ll {0};

    if(use_log_sigma)
    {
        for(int i{1};i<=num_iterations;++i)
        {
            mu_old = mu;
            log_sigma_old = log_sigma;
            mu -= learning_rate*get_tn_gradient(
                obs,
                {a,b,mu_old,exp(log_sigma_old)},
                'm'
            );
            log_sigma -= learning_rate*get_tn_gradient(
                obs,
                {a,b,mu_old,exp(log_sigma_old)},
                'l'
            );

            // prevent explosion of parameters
            log_sigma = std::max(log_sigma, -10.0); 
            log_sigma = std::min(log_sigma, 10.0);  
            mu = std::max(mu,-1e6);
            mu = std::min(mu,1e6);

            curr_ll = get_neg_ll(obs,{a,b,mu,exp(log_sigma)});

            if (curr_ll < best_ll) // early stopping checking
            {
                best_ll = curr_ll;
                best_round = i;
            }

            if (i % 10000 == 0)
            {
                std::cout << "Iteration: " << i << " mu: " << mu << " sigma: " << exp(log_sigma) << '\n';
            }

            if (i > early_stopping_rounds + best_round)
            {
                std::cout << "No improvements, so stopping at iteration " << i << '\n';
                return {a,b,mu,exp(log_sigma)};
            }

        }

        return {a,b,mu,exp(log_sigma)};
    }
    else // if optimizing using sigma without log transformation
    {
        for(int i{1};i<=num_iterations;++i)
        {
            mu_old = mu;
            sigma_old = sigma;
            mu -= learning_rate*get_tn_gradient(
                obs,
                {a,b,mu_old,sigma_old},
                'm'
            );
            sigma -= learning_rate*get_tn_gradient(
                obs,
                {a,b,mu_old,sigma_old},
                's'
            );

            // prevent explosion of parameters
            sigma = std::max(sigma, -1e5); 
            sigma = std::min(sigma, 1e5);  
            mu = std::max(mu,-1e6);
            mu = std::min(mu,1e6);

            curr_ll = get_neg_ll(obs,{a,b,mu,sigma});

            if (curr_ll < best_ll)
            {
                best_ll = curr_ll;
                best_round = i;
            }

            if (i % 1000 == 0)
            {
                std::cout << "Iteration: " << i << " mu: " << mu << " sigma: " << sigma << '\n';
            }

            if (i > early_stopping_rounds + best_round)
            {
                std::cout << "No improvements, so stopping at iteration " << i << '\n';
                return {a,b,mu,sigma};
            }
        }

        return {a,b,mu,sigma};
    }
}
