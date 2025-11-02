
#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <map>
#include <chrono>
#include <unordered_set>
//TEST THIS BEFORE WE PUT IT INTO BEEHIVE.CPP



int bee_simtime = 7; // determines how many rows printed out
float bee_timestep = 1; // timestep for bees
int bee_num = 4; // determines how many repeating columns of x1,y1,z1,x2,y2,z2....xn,yn,zn


float gen_Velocity()
{
    std::random_device generator;
    float minV = -20;
    float maxV = 20;

    std::uniform_int_distribution<int> distribution(minV,maxV);
    float random_number = distribution(generator);

    //std::cout << "Random number between: " <<  minV << " and " << maxV << ": "<< random_number << std::endl;
    return random_number;
    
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


// this is what we want and are gonna use
bool findDuplicatesEveryNthElement(const std::vector<std::vector<float>>& vec, int nstep, int colstart)
{
    //bool xtest = findDuplicatesEveryNthElement(data, step, xcol); example
    //only works with 2d vectors that have ONLY 1 row
    if (nstep <= 0) {
        std::cerr << "Error: 'n' must be a positive integer." << std::endl;
        return 0;
    }
    
    std::unordered_set<float> seen_elements;
    std::vector<float> duplicates_found;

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

bool checkrowduplicates(std::vector<std::vector<float>> vec1D)
{
    int step = 3; // Check every 3rd element (i.e., i, i+3, i+6, etc.)
    int xcol = 0;
    int ycol = 1;
    int zcol = 2;
    
    bool xtest = findDuplicatesEveryNthElement(vec1D, step, xcol);
    bool ytest = findDuplicatesEveryNthElement(vec1D, step, ycol);
    bool ztest = findDuplicatesEveryNthElement(vec1D, step, zcol);

    if (xtest==false && ytest==false && ztest==false)
    {
        std::cout << " Hurray no duplicates: "  << std::endl;
        return true;
    }
    else
    {
        std::cout << "shit we found duplicates in either x, y, or z " << std::endl;
        return false;
    }
}




class calc_movement
{ 
public:


    
    // modifies the first line of a matrix to add in random number around row 0
    std::vector<std::vector<float>> randomize_velocity_matrix_values(std::vector<std::vector<float>>TwoDMatrix)
    {
        for (int i =0; i < TwoDMatrix[0].size(); ++i)
        {
            TwoDMatrix[0][i] = gen_Velocity();
        }
        return TwoDMatrix;
    }
    
    //{{0,0,0,0,0,0,0,0,0}}

    //make the calculate movement for all time in one function
    std::vector<std::vector<float>> deltaX(int SimTime, std::vector<std::vector<float>> xyzcoord)
    {
        // this is a 2d vector that is 1 row and Nx bee number cols
        std::vector<std::vector<float>> initial_bee_pos(1,std::vector<float>(bee_num * 3,0));       // bees start at 0,0,0 the hive!
        std::vector<std::vector<float>> bee_Vi(1,std::vector<float>(initial_bee_pos[0].size(),0));  // bee initial velocity
        std::vector<std::vector<float>> bee_Vf(1,std::vector<float>(initial_bee_pos[0].size(),0));
        std::vector<std::vector<float>> bee_pos(1,std::vector<float>(initial_bee_pos[0].size(),0));
        bee_Vf = randomize_velocity_matrix_values(bee_Vf);

        matrixprint(initial_bee_pos);
        matrixprint(bee_Vi);
        matrixprint(bee_Vf);
        std::cout << std::endl;
        
        
        for ( int i  = 0; i < bee_simtime;)
        {
            std::vector<std::vector<float>> newrow(1,std::vector<float>(bee_num*3,0)); // this should be 0
            std::cout << "this is empty new row: ";
            matrixprint(newrow);
            std::cout<<std::endl;
            std::cout <<"this is i: "<< i << std::endl;

            for ( int j =0; j < initial_bee_pos[0].size(); ++j)
            {
                std::cout << "This is j: " << j << std::endl;
                //changed to xf=xi+v*t for constant velocity;
                float pos = bee_pos[i][j] + (bee_Vf[i][j]*bee_timestep);
                newrow[0][j] = pos;
                std::cout << "this is updated newrow: " << newrow[0][j] << std::endl;
                
            }

            std::cout << "this is updated newrow at end: "; //Confirms that new updated row uses newrow[0][j] = pos;
            matrixprint(newrow);
            
            //if statement goes here for newrow

            if (checkrowduplicates(newrow)==true || i< bee_simtime)
            {
                std::cout << "NO DUPES CONTINUE AS IS" << std::endl;

                bee_pos.insert(bee_pos.end(),newrow.begin(),newrow.end()); // inserted newrow into the bottom of bee_pos
                bee_Vi.push_back(bee_Vf[i]);
            
                std::vector<std::vector<float>> temp_bee_Vf(1,std::vector<float>(initial_bee_pos[0].size(),0));
            
                temp_bee_Vf = randomize_velocity_matrix_values(temp_bee_Vf); // inserts random value into temp_bee_Vf so its not a 0 values vector
                bee_Vf.insert(bee_Vf.end(),temp_bee_Vf.begin(),temp_bee_Vf.end()); // inserts temp_bee_Vf into the botom of bee_Vf for tracking

                std::cout << "This is temp_bee_Vf: ";
                matrixprint(temp_bee_Vf);
                std::cout << std::endl;
                ++i;
                
            }
            else
            {
                std::cout << "WE GOT DUPES, reset i: " << std::endl;
                break;
                
            }


            
            /*
            bee_pos.insert(bee_pos.end(),newrow.begin(),newrow.end()); // inserted newrow into the bottom of bee_pos
            bee_Vi.push_back(bee_Vf[i]);
            
            std::vector<std::vector<float>> temp_bee_Vf(1,std::vector<float>(initial_bee_pos[0].size(),0));
            
            temp_bee_Vf = randomize_velocity_matrix_values(temp_bee_Vf); // inserts random value into temp_bee_Vf so its not a 0 values vector
            bee_Vf.insert(bee_Vf.end(),temp_bee_Vf.begin(),temp_bee_Vf.end()); // inserts temp_bee_Vf into the botom of bee_Vf for tracking

            std::cout << "This is temp_bee_Vf: ";
            matrixprint(temp_bee_Vf);
            std::cout << std::endl;
            */
        
        }

        std::cout << " This is bee_pos after update";
        matrixprint(bee_pos);
        std::cout << std::endl;

        std::cout << " this is bee_vi after update: ";
        matrixprint(bee_Vi);
        std::cout << std::endl;

        std::cout << " this is bee_vf after update: ";
        matrixprint(bee_Vf);
    }
};




int main()
{
    std::vector<std::vector<float>> matrix = {
        {1, 2, 3, 11, 12, 13},
        {4, 5, 6, 14, 15, 16},
        {7, 8, 9, 17, 18, 19}
    };

    
    calc_movement movement;
    movement.deltaX(bee_simtime,matrix);

    
}







