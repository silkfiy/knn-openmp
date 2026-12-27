#include "Timer.h"

using Clock = std::chrono::steady_clock;
using Second = std::chrono::duration<double, std::ratio<1>>;

void Timer::reset()
{
    m_beg = Clock::now();
}
double Timer::elapsed() const
{
    return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
}