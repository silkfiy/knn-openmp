#pragma once
#include <vector>
#include <string>

class Dataset {
public:
	std::size_t rows = 0, cols = 0;      // cols = number of features
    std::vector<double> x;               // rows * cols, row-major
    std::vector<int> y;                  // labels, size rows

    const double* row(std::size_t i) const;
    void load_csv(const std::string& path);

};