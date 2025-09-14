/**
 * @file truncated_normal.h
 * @brief TruncNormDist class and other truncated normal declarations.
 *
 * Includes definition of truncated normal distribution class with bounds checking
 * along with declarations for functions involving the likelihood function of
 * the truncated normal distribution.
 */
#ifndef TRUNCATED_NORMAL_H_INCLUDED
#define TRUNCATED_NORMAL_H_INCLUDED

#include <vector>
#include <stdexcept>

/// Holds parameters for truncated normal distribution with input validation.
///
/// Ensures that the lower bound is strictly less than the upper bound, and that
/// the standard deviation is strictly positive. Provides read-only accessors
/// for distributional parameters.
class TruncNormDist
{
public:
    /// Construct a truncated normal distribution.
    ///
    /// @param a Lower truncation bound.
    /// @param b Upper truncation bound.
    /// @param mu Mean of truncated normal distribution.
    /// @param sigma Standard deviation of truncated normal distribution.
    ///
    /// @throw std::invalid_argument if a >= b or if sigma <= 0.
    TruncNormDist(double a, double b, double mu, double sigma)
        : m_a {a}, m_b {b}, m_mu {mu}, m_sigma {sigma}
    {
        if (!(m_a < m_b))
        {
            throw std::invalid_argument("Lower bound 'a' must be less than upper bound 'b'.");
        }
        if (m_sigma <= 0)
        {
            throw std::invalid_argument("Standard deviation must be positive.");
        }
    }

    /// Return the lower truncation bound.
    double a() const {return m_a;}

    /// Return the upper truncation bound.
    double b() const {return m_b;}

    /// Return the mean.
    double mu() const {return m_mu;}

    /// Return the standard deviation.
    double sigma() const {return m_sigma;}

private:
    double m_a {};      ///<Lower truncation bound.
    double m_b {};      ///<Upper truncation bound.
    double m_mu {};     ///<Mean of truncated normal distribution.
    double m_sigma{};   ///<Standard deviation of truncated normal distribution.
};

/// Evaluate the log-likelihood contribution of a single observation under a truncated normal distribution.
/// 
/// @param obs Single observed value.
/// @param dist Distribution parameters used to calculate log likelihood.
///
/// @return Log-likelihood contribution for the observation using provided parameters.
double get_tn_log_likelihood(double obs, const TruncNormDist& dist);

/// Calculate the negative log-likelihood of a vector of observations under a truncated normal distribution.
///
/// @param obs Vector of observations.
/// @param dist Distribution parameters used to calculate negative log-likelihood.
///
/// @return Negative log-likelihood of the vector under the parameters from dist.
double get_neg_ll(const std::vector<double>& obs, const TruncNormDist& dist);

/// Calculate the gradient of the negative log-likelihood function for a truncated normal distribution.
///
/// @param obs Vector of observations.
/// @param dist Distribution parameters used to calculate gradient.
/// @param wrt Character indicating which variable to derive with respect to (m = mu, s = sigma, l = log(sigma)).
///
/// @return Gradient of the negative log-likelihood with respect to the specified parameter.
double get_tn_gradient(const std::vector<double>& obs, const TruncNormDist& dist,char wrt);

#endif
