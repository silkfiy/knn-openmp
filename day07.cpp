#include <omp.h>
#include "Dataset.h"
#include "Timer.h"
#include "kNN.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>
#include <queue>
#include <cstdio>

void practice() {
    int tid;
    int total{ 0 };
    std::vector<double> v(100);
    omp_set_num_threads(20);

    #pragma omp parallel private(tid)
    {

        /* Obtain and print thread id */
        tid = omp_get_thread_num();
        printf("Hello World from thread = %d\n", tid);

        #pragma omp for reduction(+:total)
        for (int i{}; i < v.size(); ++i) {
            v[i] = i;
            total += i;
        }

    }  /* All threads join master thread and terminate */
    std::cout << "Total: " << total << '\n';
    for (double i : v) {
        std::cout << i << '\n';
    }
}
std::vector<int> predict_all_parallel(const Dataset& train, const Dataset& test, int k, int nthreads = 1) {
    std::size_t test_size{ test.rows };
    std::vector<int> out(test_size);
    omp_set_num_threads(nthreads);
    #pragma omp parallel for
    for (int i{}; i < test_size; ++i) {
        out[i] = predict_one(train, test.row(i), k);
    }
    return out;
}

std::string calc_time(Dataset train, Dataset test, int nthreads) {
    double time{};
    std::string out{};

    Timer t;
    auto pred = predict_all_parallel(train, test, 5, nthreads);
    time = t.elapsed();

    out += "Num Threads: " + std::to_string(nthreads) + '\n';
    out += "Time taken: " + std::to_string(time) + " seconds\n";
    out += "Accuracy: " + std::to_string(accuracy(pred, test.y)) + '\n';

    return out;
}


int main() {

    // practice();
    Dataset train;
    Dataset test;
    train.load_csv("train.csv");
    test.load_csv("test.csv");
    std::vector<int> thread_counts{ 1,2,4,8,16,20 };
    std::vector<std::string> outputs{};
    outputs.reserve(thread_counts.size());

    for (int i : thread_counts) {
        auto result = calc_time(train, test, i);
        outputs.push_back(result);
    }

    std::ofstream file("output.txt");
    if (!file) {
        std::cerr << "Couldn't open file\n";
    }

    for (std::string s : outputs) {
        std::cout << s << '\n';
        file << s << '\n';
    }

}