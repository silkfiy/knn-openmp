#pragma once
#include "Dataset.h"
#include <iostream>

std::vector<int> top_k(const std::vector<std::pair<double, int>>& a, std::size_t k);
int majority_vote(const std::vector<int>& labels);
double sq_dist(const double* a, const double* b, std::size_t n);
int predict_one(const Dataset& train, const double* query, int k);
std::vector<int> predict_all(const Dataset& train, const Dataset& test, int k);
double accuracy(const std::vector<int>& pred, const std::vector<int>& truth);