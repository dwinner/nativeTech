#pragma once

#include <chrono>

class Benchmark
{
public:
   void Start();

   void End();

   long double GetNanoseconds() const;

   long double GetMicroseconds() const;

   long double GetMilliseconds() const;

   long double GetSeconds();

   long double GetMinutes() const;

   std::chrono::duration<long double> GetElapsedTimeSpan() const;

private:
   std::chrono::duration<long double> elapsedTime_;
   std::chrono::time_point<std::chrono::high_resolution_clock> startTime_;
   std::chrono::time_point<std::chrono::high_resolution_clock> endTime_;
};
