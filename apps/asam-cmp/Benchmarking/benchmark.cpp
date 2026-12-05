#include "benchmark.h"
#include <chrono>
#include <ratio>

using namespace std::chrono;

void Benchmark::Start()
{
   startTime_ = high_resolution_clock::now();
}

void Benchmark::End()
{
   endTime_ = high_resolution_clock::now();
   elapsedTime_ = endTime_ - startTime_;
}

long double Benchmark::GetNanoseconds() const
{
   return duration<long double, nanoseconds::period>(elapsedTime_).count();
}

long double Benchmark::GetMicroseconds() const
{
   return duration<long double, microseconds::period>(elapsedTime_).count();
}

long double Benchmark::GetMilliseconds() const
{
   return duration<long double, milliseconds::period>(elapsedTime_).count();
}

long double Benchmark::GetSeconds()
{
   return duration<long double>(elapsedTime_).count();
}

long double Benchmark::GetMinutes() const
{
   return duration<long double, minutes::period>(elapsedTime_).count();
}

duration<long double> Benchmark::GetElapsedTimeSpan() const
{
   return duration<long double>{elapsedTime_};
}
