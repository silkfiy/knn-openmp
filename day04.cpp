#include <iostream>
#include <vector>
#include <functional>
#include <queue>
#include <random>
#include <utility>
#include <chrono>
#include <cassert>

class Timer
{
private:
    // Type aliases to make accessing nested type easier
    using Clock = std::chrono::steady_clock;
    using Second = std::chrono::duration<double, std::ratio<1> >;

    std::chrono::time_point<Clock> m_beg{ Clock::now() };

public:
    void reset()
    {
        m_beg = Clock::now();
    }

    double elapsed() const
    {
        return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
    }
};

struct Dataset {
    std::size_t rows = 0, cols = 0;      // cols = number of features
    std::vector<double> x;               // rows * cols, row-major
    std::vector<int> y;                  // labels, size rows
};

const double* row(const Dataset& d, std::size_t i) {
    return &d.x[d.cols * i];
}

std::vector<std::pair<double, int>> top_k(const std::vector<double>& a, std::size_t k) {
    assert(k <= a.size());

    std::priority_queue<std::pair<double, int>> pq;
    std::vector<std::pair<double, int>> out(k);
    for (std::size_t i{ 0 }; i < a.size(); i++) {
        if (pq.size() < k) {
            pq.emplace(a[i], static_cast<int>(i));
        } else if (pq.top().first > a[i]) {         // check & skip: O(1); push and pop: O(logn)
            pq.pop();
            pq.emplace(a[i], static_cast<int>(i));
        }
    }
    for (std::size_t i = k; i > 0; --i) {
        out[i - 1] = pq.top();
        pq.pop();
    }
    return out;
}

int majority_vote(const std::vector<int>& labels) {
    assert(!labels.empty());

    std::vector<int> counts(10);
    for (int i : labels) {
        counts[i]++;
    }
    int greatest{};
    for (int i{}; i < 10; ++i) {
        if (counts[i] > counts[greatest])
            greatest = i;
    }
    return greatest;
}

int main() {
    const std::size_t n = 1'000'000;
    const std::size_t k = 10;
    int count{};

    std::mt19937 rng(42);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    std::vector<double> v(n);
    for (double& x : v) x = dist(rng);

    // Timing top_k vs std::sort
    {
        Timer t;
        top_k(v, k);
        std::cout << "Time taken (top_k): " << t.elapsed() << " seconds\n";
    }

    std::vector<std::pair<double, int>> all(n);
    for (std::size_t i = 0; i < n; ++i) all[i] = { v[i], static_cast<int>(i) };
    
    {
        Timer t;
        std::sort(all.begin(), all.end());
        std::cout << "Time taken (sort): " << t.elapsed() << " seconds\n";
    }

    // checking if top_k actually works
    std::vector<std::pair<double, int>> result{ top_k(v, k) };

    bool ok = true;
    for (std::size_t i = 0; i < k; ++i)
        if (result[i] != all[i]) ok = false;

    std::cout << (ok ? "match\n" : "MISMATCH\n");

    // test majority_vote
    std::cout << "\n";
    // basic
    std::cout << majority_vote({ 1,0,1,2 }) << "\n";            // 1
    std::cout << majority_vote({ 1,0,1,2,1 }) << "\n";          // 1
    std::cout << majority_vote({ 0,1,1,0,1 }) << "\n";          // 1
    std::cout << majority_vote({ 8,8,8,1,1,1,1 }) << "\n";      // 1 (4 votes beats 3)

    // single element / all the same
    std::cout << majority_vote({ 0 }) << "\n";                  // 0
    std::cout << majority_vote({ 9 }) << "\n";                  // 9
    std::cout << majority_vote({ 5,5,5,5 }) << "\n";            // 5

    // boundaries (first and last slots of counts)
    std::cout << majority_vote({ 0,0,5 }) << "\n";              // 0
    std::cout << majority_vote({ 9,9,0 }) << "\n";              // 9

    // ties: smallest label should win
    std::cout << majority_vote({ 3,3,7,7 }) << "\n";            // 3
    std::cout << majority_vote({ 7,7,3,3 }) << "\n";            // 3 (order shouldn't matter)
    std::cout << majority_vote({ 2,4,6 }) << "\n";              // 2 (three-way tie)
    std::cout << majority_vote({ 4,4,9,9,9,4,1 }) << "\n";      // 4 (4 and 9 both have 3)
    std::cout << majority_vote({ 9,8,7,6,5,4,3,2,1,0 }) << "\n"; // 0 (everything ties)

}