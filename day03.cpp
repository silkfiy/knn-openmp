#include <iostream>
#include <vector>
#include <cmath>

void swap_ref(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
}

void swap_ptr(int* a, int* b) {
	int temp = *a;
	*a = *b;
	*b = temp;
}

double dist(const double* a, const double* b, std::size_t n) {
    double sumOfSquares{ 0 };
    for (std::size_t i{ 0 }; i < n; i++) {
        sumOfSquares += std::pow(a[i] - b[i], 2);
    }
    return std::sqrt(sumOfSquares);
}

int main() {
	std::vector<double> a = { 0.0, 0.0, 0.0 };
	std::vector<double> b = { 1.0, 2.0, 2.0 };
	std::cout << dist(a.data(), b.data(), a.size()) << "\n";    // expect 3
}