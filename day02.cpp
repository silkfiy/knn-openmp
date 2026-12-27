// kNN.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <cmath>

double dist(const std::vector<double>& v1, const std::vector<double>& v2) 
{
    std::size_t len{ v1.size() };
    if (len != v2.size()) return -1;
    double sumOfSquares{ 0 };

    for (std::size_t i{ 0 }; i < len; i++)
    {
        sumOfSquares += std::pow(v1[i] - v2[i], 2);
    }

    double out{ std::sqrt(sumOfSquares) };
    return out;
}

int main()
{
    std::vector<double> p = { 1.0, 2.0 };
    std::vector<double> q = { 4.0, 6.0 };
    std::cout << dist(p, q) << "\n";    // expect 5

    std::vector<double> a = { 0.0, 0.0, 0.0 };
    std::vector<double> b = { 1.0, 2.0, 2.0 };
    std::cout << dist(a, b) << "\n";    // expect 3
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
