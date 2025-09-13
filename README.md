# Truncated Normal Distribution Gradient Descent

A C++ implementation for maximum likelihood estimation (MLE) of truncated normal distribution parameters using gradient descent.

## Overview

This project implements a complete pipeline for:
- Generating random samples from a truncated normal distribution
- Estimating distribution parameters using gradient descent
- Configurable parameters via JSON configuration
- Numerical stability through log-sigma parameterization

## Features

- **Truncated Normal Distribution**: Full implementation with proper bounds checking
- **Gradient Descent MLE**: Simultaneous optimization of μ and σ parameters
- **Numerical Stability**: Optional log(σ) parameterization to prevent negative standard deviations
- **JSON Configuration**: Easy parameter tuning without recompilation
- **Input Validation**: Error handling and parameter validation
- **CSV Output**: Generated data export for further analysis

## Dependencies

- **C++20** or later
- **CMake** 3.20+ (for CMake build)
- **Boost** (for mathematical functions)
- **nlohmann/json** (for JSON parsing)

### Installation

#### macOS (using Homebrew)
```bash
brew install boost cmake
```

#### Ubuntu/Debian
```bash
sudo apt-get install libboost-all-dev cmake
```

## Building

### Simple Compilation (requires changing directories in main.cpp)
```bash
clang++ -std=c++20 \
  -I "include" \
  -I /opt/homebrew/opt/boost/include \
  -I external/json/include \
  src/main.cpp src/utils.cpp src/truncated_normal.cpp src/gradient_descent.cpp \
  -o app
```

### With CMake (Recommended)
```bash
mkdir build && cd build
cmake ..
make
./bin/truncnorm_mle
```

**Note:** CMake is required for this build method. Install with:
- macOS: `brew install cmake`
- Ubuntu: `sudo apt-get install cmake`

## Build Options

### CMake Build (Recommended)
- Handles dependencies automatically
- Cross-platform compatible

### Direct Compilation
- Requires configuration of Boost and nlohmann::json
- Simpler for quick testing
- Platform-specific paths required

## Usage

### 1. Configuration
Edit `data/config.json` to set your parameters:

```json
{
    "mu": 6.0,              // True mean
    "sigma": 1.0,           // True standard deviation
    "a": 0.0,               // Lower truncation bound
    "b": 20.0,              // Upper truncation bound
    "n": 100000,            // Number of samples to generate
    "learning_rate": 1e-6,  // Gradient descent step size
    "num_iterations": 200000, // Maximum iterations
    "use_log_sigma": true   // Use log(σ) for numerical stability
}
```

### 2. Run the Program
```bash
./truncnorm_mle
```

### 3. Output
The program will:
1. Load configuration from `data/config.json`
2. Generate `n` samples from the specified truncated normal distribution
3. Estimate parameters using gradient descent
4. Save generated data to `data/output.csv`
5. Print both true and estimated parameters

## Project Structure

```
├── include/
│   ├── truncated_normal.h    # Distribution class and likelihood functions
│   ├── gradient_descent.h    # MLE optimization
│   ├── utils.h              # Utilities and configuration
│   └── json.hpp             # nlohmann/json library
├── src/
│   ├── main.cpp             # Main program
│   ├── truncated_normal.cpp # Distribution implementation
│   ├── gradient_descent.cpp # Optimization implementation
│   └── utils.cpp            # Utility functions
├── data/
│   ├── config.json          # Configuration file
│   └── output.csv           # Generated data (created at runtime)
├── CMakeLists.txt           # CMake build configuration
├── .gitignore               # Git ignore rules
├── LICENSE                  # Project license
├── TODO.txt                 # Development notes
└── README.md                # This file
```

## Mathematical Background

### Truncated Normal Distribution
The probability density function of a truncated normal distribution is:

```
f(x) = φ((x-μ)/σ) / [σ(Φ((b-μ)/σ) - Φ((a-μ)/σ))]
```

Where:
- `φ` is the standard normal PDF
- `Φ` is the standard normal CDF
- `[a,b]` is the truncation interval

### Gradient Descent
The algorithm minimizes the negative log-likelihood:

```
L(μ,σ) = -∑[log(f(x_i))]
```

Using analytical gradients with respect to μ and σ (or log(σ)).

## Configuration Parameters

| Parameter | Description | Default | Range |
|-----------|-------------|---------|-------|
| `mu` | Distribution mean | 5.0 | ℝ |
| `sigma` | Standard deviation | 2.0 | (0,∞) |
| `a` | Lower truncation bound | 0.0 | ℝ |
| `b` | Upper truncation bound | 10.0 | ℝ |
| `n` | Number of samples | 10000 | ℕ+ |
| `learning_rate` | Gradient step size | 1e-6 | (0,1) |
| `num_iterations` | Max iterations | 20000 | ℕ+ |
| `use_log_sigma` | Use log(σ) parameterization | true | boolean |

## Error Handling

The program includes comprehensive error handling:
- **Input Validation**: Ensures `a < b` and `σ > 0`
- **File I/O**: Graceful handling of missing config files
- **Mathematical Edge Cases**: Division by zero protection

## Performance Notes

- **Early Stopping**: Algorithm stops if no improvement for 25 iterations
- **Numerical Stability**: Log-sigma parameterization prevents negative standard deviations
- **Memory Efficient**: Uses `std::vector` for dynamic sizing
- **Optimized Math**: Uses Boost for faster PDF calculations

## Example Output

```
The parameters for the truncated normal distribution are set at:
a: 0, b: 20
mu: 6, sigma: 1
Generating data...
Fitting MLE estimates using gradient descent...
Iteration: 10000 mu: 5.98 sigma: 0.99
MLE-estimated parameters for generated data:
a: 0, b: 20
mu: 5.98, sigma: 0.99
Writing to csv...
```

## License

This project is open source. Please check the license file for details.

## Acknowledgments

- [nlohmann/json](https://github.com/nlohmann/json) for JSON parsing
- [Boost](https://www.boost.org/) for mathematical functions
- LearnCpp.com for random number generation utilities
