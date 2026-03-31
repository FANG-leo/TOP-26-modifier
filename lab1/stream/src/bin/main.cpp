#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <functional>
#include <numeric>
#include <string>
#include <vector>

#include <fmt/core.h>
#include <stream/stream.hpp>

constexpr size_t ONE_MIB   = 134'217'728;
constexpr size_t N_SAMPLES = 11;

namespace utils {

auto mean(std::array<double, N_SAMPLES> const& samples) -> double {
  return std::accumulate(samples.begin(), samples.end(), 0.0) / double(N_SAMPLES);
}

auto standard_deviation(std::array<double, N_SAMPLES> const& samples, double mean) {
  double tmp = 0.0;
  std::for_each(samples.begin(), samples.end(), [&](auto e) { tmp += (e - mean) * (e - mean); });
  tmp /= double(N_SAMPLES - 1);
  return std::sqrt(tmp) * 100.0 / mean;
}

} // namespace utils

template <typename Fn, typename... Args>
auto benchmark(std::string const& name, size_t size, size_t bytes_per_element, Fn fn, Args&&... args) -> void {
  std::array<double, N_SAMPLES> epochs;

  for (size_t it = 0; it < N_SAMPLES; ++it) {
    auto t0 = std::chrono::steady_clock::now();
    for (size_t rep = 0; rep < 100; ++rep) {
      std::invoke(fn, std::forward<Args>(args)...);
    }
    auto t1    = std::chrono::steady_clock::now();
    epochs[it] = std::chrono::duration<double>(t1 - t0).count() / 100.0;
  }

  double mean          = utils::mean(epochs);
  double sdev          = utils::standard_deviation(epochs, mean);
  double bandwidth_gbs = (double(size) * double(bytes_per_element)) / mean / 1.0e9;
  fmt::print("{:>16} {:9.6f} s {:9.3f} GB/s +/- {:4.2f}%\n", name, mean, bandwidth_gbs, sdev);
}

auto main(int argc, char* argv[]) -> int {
  size_t size = ONE_MIB / sizeof(double);
  if (argc == 2) {
    size = size_t(std::atoi(argv[1]));
  }

  std::vector<double> a(size);
  std::vector<double> b(size);
  std::vector<double> c(size);

  stream::init(a, 1.0);
  stream::init(b, 1.0);
  stream::init(c, 0.0);

  stream::copy(c, a);
  benchmark("stream::mul", size, 2 * sizeof(double), [&]() { stream::mul(b, 2.0, c); });
  stream::add(a, b, c);
  benchmark("stream::triad", size, 3 * sizeof(double), [&]() { stream::triad(c, 0.5, a, b); });
  [[maybe_unused]] auto _ = stream::dot(a, b);

  return 0;
}
