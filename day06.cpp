#include "Dataset.h"
#include "kNN.h"
#include "Timer.h"
#include <iostream>
#include <cassert>
#include <functional>
#include <queue>
#include <chrono>
#include <fstream>
#include <stdexcept>

int main() {
    Dataset train;
    Dataset test;
    train.load_csv("train_small.csv");
    test.load_csv("test_small.csv");

    Timer t;
    auto pred = predict_all(train, test, 5);

    std::cout << "Time taken: " << t.elapsed() << " seconds\n";
    std::cout << "Accuracy: " << accuracy(pred, test.y);

    // export
    std::ofstream out("pred.csv");
    if (!out) throw std::runtime_error("could not open pred.csv");
    for (int p : pred) out << p << '\n';

}