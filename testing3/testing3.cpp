#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <map>
#include <chrono>
#include <unordered_set>


float vectorprint(std::vector<float> vector)
{
    std::cout << "Vector elements: ";
    for (float x : vector) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}


int matrixprint(std::vector<std::vector<float>> matrix)
{
    for (size_t i = 0; i < matrix.size(); ++i) { // Iterate through rows
        for (size_t j = 0; j < matrix[i].size(); ++j) { // Iterate through columns of the current row
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl; // Newline after each row
    }
    return 0;
}

void multiplyRowByConstant(std::vector<std::vector<float>>& matrix, int rowIndex, float constant) {
    // Check if the rowIndex is valid
    if (rowIndex >= 0 && rowIndex < matrix.size()) {
        // Iterate through each element in the specified row
        for (float& element : matrix[rowIndex]) {
            element *= constant; // Multiply the element by the constant
        }
    } else {
        std::cerr << "Error: Invalid row index." << std::endl;
    }
}


float weather_affect_randomnum()
{// in fahrenheit to slow or speedup the bee
    // make a seperate list that changes the weather attribute every 60 ticks using bee time

    std::random_device generator;
    float minV = 32.00;
    float maxV = 120.00;

    std::uniform_real_distribution<float> distribution(minV,maxV);
    float random_number = distribution(generator);
    float rounded_number = std::round(random_number * 1000.0f) / 1000.0f;
        
    return rounded_number/100;
        
}



std::vector<float> flower_sepx(std::vector<std::vector<float>> Input3DMatrix)
{
    std::vector<float> x;
    for (int i =0; i < Input3DMatrix.size(); ++i)
    {
        for (int j=0; j< Input3DMatrix[0].size(); j+=3)
        {
            x.push_back(Input3DMatrix[i][j]);
        }
    }
    return x;
}

int main()
{

    

    
    std::vector<std::vector<float>> numbers = {{3,1, 2, 3, 2, 5,1}};

    std::vector<float> weather = {100,111};

    //std::vector<std::vector<int>> data = {
    //    {1, 5, 2, 8, 3, 5, 4, 1, 6, 9, 7, 2, 10, 11, 5}};
    
    std::vector<std::vector<float>> data = {
        {1, 5, 2, 8, 3, 5, 4, 1, 6, 9, 7, 2, 10, 11, 5},
        {1, 9, 7, 8, 3, 5, 4, 1, 6, 9, 9, 7, 10, 11, 5}};


    std::vector<float> flower_test = flower_sepx(data);
    vectorprint(flower_test);
    
    
    return 0;
}
