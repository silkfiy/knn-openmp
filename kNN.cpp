#include "Dataset.h"
#include "kNN.h"
#include <iostream>
#include <cassert>
#include <functional>
#include <queue>
#include <chrono>
#include <fstream>
#include <stdexcept>

// Done on Day 6

std::vector<int> top_k(const std::vector<std::pair<double, int>>& a, std::size_t k) {
    assert(k <= a.size());

    std::priority_queue<std::pair<double, int>> pq;
    std::vector<int> out(k);
    for (std::size_t i{ 0 }; i < a.size(); i++) {
        if (pq.size() < k) {
            pq.emplace(a[i]);
        }
        else if (pq.top().first > a[i].first) {         // check & skip: O(1); push and pop: O(logn)
            pq.pop();
            pq.emplace(a[i]);
        }
    }
    for (std::size_t i = k; i > 0; --i) {
        out[i - 1] = pq.top().second;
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

double sq_dist(const double* a, const double* b, std::size_t n) {
    double sumOfSquares{ 0 };
    for (std::size_t i{ 0 }; i < n; i++) {
        sumOfSquares += std::pow(a[i] - b[i], 2);
    }
    return sumOfSquares;
}
int predict_one(const Dataset& train, const double* query, int k) {
    std::vector<std::pair<double, int>> dists(train.rows);
    for (std::size_t i{}; i < train.rows; ++i) {
        auto ptr = train.row(i);
        dists[i] = { sq_dist(ptr, query, train.cols), train.y[i] };
    }
    std::vector<int> closest = top_k(dists, k);
    return majority_vote(closest);
}
std::vector<int> predict_all(const Dataset& train, const Dataset& test, int k) {
    std::size_t test_size{ test.rows };
    std::vector<int> out;
    out.reserve(test_size);
    for (std::size_t i{}; i < test_size; ++i) {
        out.push_back(predict_one(train, test.row(i), k));
    }
    return out;
}
double accuracy(const std::vector<int>& pred, const std::vector<int>& truth) {
    assert(pred.size() == truth.size());

    std::size_t size{ pred.size() };
    double matches{};
    for (std::size_t i{}; i < size; ++i) {
        if (pred[i] == truth[i])
            matches += 1.0;
    }
    return matches / size;
}