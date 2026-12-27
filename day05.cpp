#include "Dataset.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

// Data: mnist 784

int main()
{
    Dataset train;
    Dataset test;
    train.load_csv("train_small.csv");
    test.load_csv("test_small.csv");

    std::cout << "Train size: (" << train.rows << ", " << train.cols << ")\n";
    std::cout << "Test size: (" << test.rows << ", " << test.cols << ")\n";

    auto ptr = train.y.begin();
    for (int i{}; ++i < 6;) {
        std::cout << *(ptr + i) << "\n";
    }
}