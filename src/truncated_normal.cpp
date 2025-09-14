/**
 * @file truncated_normal.cpp
 * @brief Implementation of truncated normal distribution utilities
 *
 * Provides function definitions for operations related to the truncated normal distribution.
 */
#include "truncated_normal.h"
#include <boost/math/distributions/normal.hpp> // for normal_distribution, faster than <cmath>
#include <cmath> // for exp, log, erf
#include <vector>
#include <numbers>
#include <limits>
#include <stdexcept>

double get_tn_log_likelihood(double obs, const TruncNormDist& dist)
{
    boost::math::normal normal_dist {dist.mu(),dist.sigma()}; // for faster cdf calculation
    if (obs < dist.a() || obs > dist.b())
    {
        return -std::numeric_limits<double>::infinity();
    }
    double term1 {
        (-1.0/2.0)*pow(
            (obs - dist.mu())/dist.sigma(),
            2.0
        )
    }; // (-1/2)[(x-mu)/sigma]^2
    double term2 {
        log(
            sqrt(
                2*std::numbers::pi*pow(
                    dist.sigma(),2.0
                )
            )
        )
    }; // log(sqrt(2*pi*sigma^2))
    double term3 {
        log(
            0.5*erf(
                (dist.b()-dist.mu())/(dist.sigma()*sqrt(2.0))
            ) - 0.5*erf(
                (dist.a()-dist.mu())/(dist.sigma()*sqrt(2.0))
            )
        )
    }; // log(0.5*erf(b-mu/sigma*sqrt(2)) - 0.5*erf(a-mu/sigma*sqrt(2)))
    return term1 - term2 - term3;
}

double get_neg_ll(const std::vector<double>& obs, const TruncNormDist& dist)
{
    double out {0};
    for (double e:obs)
    {
        out += -get_tn_log_likelihood(e,dist);
    }

    return out;
}

double get_tn_gradient(const std::vector<double>& obs, const TruncNormDist& dist,char wrt)
{
    if (wrt != 'm' && wrt != 's' && wrt != 'l')
    {
        throw std::invalid_argument("Gradient must be derived with respect to mu (m), sigma (s), or log(sigma) (l).");
    }
    double erf_exp_b {(dist.b()-dist.mu())/(dist.sigma()*sqrt(2))};
    double erf_exp_a {(dist.a()-dist.mu())/(dist.sigma()*sqrt(2))};
    double n {static_cast<double>(std::ssize(obs))};
    double out {0};
    boost::math::normal normal_dist {dist.mu(),dist.sigma()}; // for faster pdf calculation

    // term used in all gradients as a denominator, added divide by 0 protection
    double erf_diff {(erf(erf_exp_b) - erf(erf_exp_a))};
    if (std::abs(erf_diff)<1e-10)
    {
        erf_diff = 1e-10;
    }

    if (wrt == 'm') // gradient with resepect to mu
    {
        double term1 {0};
        for(auto e: obs)
        { 
            term1+=(e - dist.mu());
        }
        term1 /= pow(dist.sigma(),2.0);

        double term2 { 
            n * (
                -2.0*(boost::math::pdf(normal_dist,dist.b()) - boost::math::pdf(normal_dist,dist.a()))
            ) / erf_diff
        };

        out = term1 - term2;
    }

    if (wrt == 's') // gradient with respsect to sigma
    {
        double term1 {0};
        for (auto e: obs)
        { // sum of (observation-mu)^2
            term1+=pow(e-dist.mu(),2.0);
        }
        term1/=pow(dist.sigma(),3.0);
        double term2 {n/dist.sigma()};


        double term3 {
            n * (
                (2.0/dist.sigma())*((dist.mu() - dist.b())*boost::math::pdf(normal_dist,dist.b()) - (dist.mu() - dist.a())*boost::math::pdf(normal_dist,dist.a()))
            ) / erf_diff
        };

        out = term1 - term2 - term3;
    }

    if(wrt == 'l')// by chain rule, derivative wrt log sigma is sigma * partial deriv of neg log like wrt sigma
    {   // partial derivative of sigma wrt log(sigma) is sigma bc sigma = exp(log(sigma)) so derivative is exp(log(sigma)) = sigma
        // have to apply negative to avoid double negation
        out = dist.sigma() * -get_tn_gradient(obs, dist, 's');
    }

    // negative so it's negative log likelihood
    return -out;
}
