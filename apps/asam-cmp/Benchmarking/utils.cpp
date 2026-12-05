#include "utils.h"
#include <numeric>
#include "benchmark.h"

long double AverageNanos(const std::function<size_t()>& aMeasureFn, const int atmCount)
{
   std::vector<long double> attempts;
   attempts.reserve(atmCount);
   Benchmark benchmark{};
   for (int i{0}; i < atmCount; i++)
   {
      benchmark.Start();
      [[maybe_unused]] size_t size = aMeasureFn();
      benchmark.End();
      long double nanos = benchmark.GetNanoseconds();
      attempts.push_back(nanos);
   }

   const long double reducedVal = std::reduce(attempts.begin(), attempts.end());
   const long double avgNanos = reducedVal / static_cast<long double>(attempts.size());
   return avgNanos;
}
