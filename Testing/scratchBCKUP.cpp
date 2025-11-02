



#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm> // For std::sort if you choose that method

void google_ver(std::vector<std::vector<int>> numbers)
{
    for (auto it = numbers[0].begin(); it != numbers[0].end(); ++it) {

        // Search the range *before* the current element
        std::cout <<"this is *it " << *it << std::endl;
        auto found_before = std::find(numbers[0].begin(), it, *it);
        
        // Search the range *after* the current element
        auto found_after = std::find(std::next(it), numbers[0].end(), *it);

        if (found_before != it || found_after != numbers[0].end()) {
            std::cout << *it << " is a duplicate (excluding itself)." << std::endl;
        } else {
            std::cout << *it << " is unique (excluding itself)." << std::endl;
        }
    }
}

// this is what we want and are gonna use
bool findDuplicatesEveryNthElement(const std::vector<std::vector<int>>& vec, int nstep, int colstart)
{
    //bool xtest = findDuplicatesEveryNthElement(data, step, xcol); example
    //only works with 2d vectors that have ONLY 1 row
    if (nstep <= 0) {
        std::cerr << "Error: 'n' must be a positive integer." << std::endl;
        return 0;
    }

    
    std::unordered_set<int> seen_elements;
    std::vector<int> duplicates_found;

    // Iterate through the vector, checking every 'n'th element
    for (size_t i = colstart; i < vec[0].size(); i += nstep) {
        std::cout << "the i value is: " << i <<"  " << "the matrix value is: " << vec[0][i]<< std::endl;
        if (seen_elements.count(vec[0][i])) { //seen_elements.count(vec[0][i]) checks if vec's value is found in seen_elements since it only can contain unqiue elements once
            // Element is a duplicate within the 'n'th element sequence
            duplicates_found.push_back(vec[0][i]);
        } else {
            seen_elements.insert(vec[0][i]);
        }
    }

    if (!duplicates_found.empty()) {
        std::cout << "Duplicates found in every " << nstep << "th element sequence: ";
        // Remove duplicate entries from the duplicates_found vector itself
        std::sort(duplicates_found.begin(), duplicates_found.end());
        duplicates_found.erase(std::unique(duplicates_found.begin(), duplicates_found.end()), duplicates_found.end());
        for (int val : duplicates_found) {
            std::cout << val << " "; // prints out the duplicate value 
        }
        std::cout << std::endl;
        return true;
        
    } else {
        std::cout << "No duplicates found in every " << nstep << "th element sequence." << std::endl;
        return false;
    }

}

int main() {
    std::vector<std::vector<int>> numbers = {{3,1, 2, 3, 2, 5,1}};
    //googlever(numbers);
    
    std::vector<std::vector<int>> data = {{1, 5, 2, 8, 3, 5, 4, 1, 6, 9, 7, 2, 10, 11, 5}};
    int step = 3; // Check every 3rd element (i.e., i, i+3, i+6, etc.)
    int xcol = 0;
    int ycol = 1;
    int zcol = 2;
    
    bool xtest = findDuplicatesEveryNthElement(data, step, xcol);
    bool ytest = findDuplicatesEveryNthElement(data, step, ycol);
    bool ztest = findDuplicatesEveryNthElement(data, step, zcol);

    
    if (xtest==false && ytest==false && ztest==false)
    {
        std::cout << " Hurray no duplicates: "  << std::endl;
    }
    else
    {
        std::cout << "shit we found duplicates " << std::endl;
    }
    
    return 0;
}
















