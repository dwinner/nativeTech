#pragma once

#include <functional>

long double AverageNanos(const std::function<size_t()>& aMeasureFn, int atmCount);
