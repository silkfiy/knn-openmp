#include "Dataset.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

const double* Dataset::row(std::size_t i) const {
	return &x[cols * i];
}

void Dataset::load_csv(const std::string& path) {
	std::ifstream file(path);

	if (!file.is_open()) {
		throw std::runtime_error("Could not open " + path);
	}

	std::string line;
	
	while (std::getline(file, line)) {
		std::stringstream ss(line);
		std::string cell;

		while (std::getline(ss, cell, ',')) {
			if (ss.peek() == std::char_traits<char>::eof())
				y.push_back(std::stod(cell));
			else
				x.push_back(std::stod(cell));

		}
	}

	rows = y.size();
	cols = x.size() / rows;

	file.close();
}