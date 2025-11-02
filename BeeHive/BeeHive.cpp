#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <map>
#include <chrono>
#include "BeeHive.h"
#include "matplotlibcpp.h"
#include <unordered_set>


//Δx = (v + v₀)/2 * t

namespace plt = matplotlibcpp;





//TEST THIS BEFORE WE PUT IT INTO BEEHIVE.CPP



int bee_simtime = 60*20; // determines how many rows printed out, must use multiple of 60 for weather scaling
float bee_timestep = 1; // timestep for bees
int bee_num = 40; // determines how many repeating columns of x1,y1,z1,x2,y2,z2....xn,yn,zn


float gen_Velocity()
{//bees move 15-20 mph or ~9 meters per second
    std::random_device generator;
    float minV = -9.00;
    float maxV = 9.00;

    std::uniform_real_distribution<float> distribution(minV,maxV);
    float random_number = distribution(generator);
    float rounded_number = std::round(random_number * 1000.0f) / 1000.0f;
    
    //std::cout << "Random number between: " <<  minV << " and " << maxV << ": "<< random_number << std::endl;
    //return random_number;
    return rounded_number;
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
        //std::cout << "the ith value is: " << i <<"  " << "the matrix value is: " << vec[0][i]<< std::endl;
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

    float upper_boundary_limit = 300;
    float lower_boundary_limit = -300;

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

    std::vector<float> weather_attribute_list()
    {
        std::vector<float> weather_list_attribute(1,0);
        for (int i=0;i< bee_simtime;++i)
        {
            if (i%60==0)
            {
                std::vector<float> temp_weather(60,weather_affect_randomnum());
                weather_list_attribute.insert(weather_list_attribute.end(),temp_weather.begin(),temp_weather.end());
                std::cout << "We got i%60: " << std::endl;
                continue;
            }
            else
            {
                continue;
            }
        }
        return weather_list_attribute;
    }

    std::vector<float> temperature_list(std::vector<float> weather_list_input){
        float constant = 100;
        std::vector<float> temperature_list = weather_list_input;
        for (float& element: temperature_list)
        {
            element *= constant;
        }
        return temperature_list;
    }

    
    //make the calculate movement for all time in one function
    std::vector<std::vector<float>> deltaX(int SimTime,std::vector<float> weather_effect_input)
    {
        // this is a 2d vector that is 1 row and Nx bee number cols
        std::vector<std::vector<float>> initial_bee_pos(1,std::vector<float>(bee_num * 3,0));       // bees start at 0,0,0 the hive!
        std::vector<std::vector<float>> bee_Vi(1,std::vector<float>(initial_bee_pos[0].size(),0));  // bee initial velocity
        std::vector<std::vector<float>> bee_Vf(1,std::vector<float>(initial_bee_pos[0].size(),0));
        std::vector<std::vector<float>> bee_pos(1,std::vector<float>(initial_bee_pos[0].size(),0));
        bee_Vf = randomize_velocity_matrix_values(bee_Vf);
        
        matrixprint(initial_bee_pos);
        matrixprint(bee_Vi);
        std::cout << "This is bee_VF initial" << std::endl;
        matrixprint(bee_Vf);
        std::cout << std::endl;
        
        
        for ( int i  = 0; i < bee_simtime;)
        {
            std::vector<std::vector<float>> newrow(1,std::vector<float>(bee_num*3,0)); // this should be 0
            //std::cout << "this is empty new row: ";
            //matrixprint(newrow);
            //std::cout<<std::endl;
            std::cout <<"this is i outer loop: "<< i << std::endl;

            for ( int j =0; j < initial_bee_pos[0].size();)
            {
                //std::cout << "This is j inner loop: " << j << std::endl;
                //std::cout << "This is weather_effect_input: "<<std::endl;
                //std::cout << weather_effect_input[i] << std::endl;
                //std::cout << weather_effect_input.size() << std::endl;
                
                //changed to xf=xi+v*t for constant velocity;
                float pos = bee_pos[i][j] + (bee_Vf[i][j]*bee_timestep);

                if (pos < upper_boundary_limit && pos > lower_boundary_limit )
                {
                    newrow[0][j] = pos;
                    //std::cout << "this is updated newrow which is position: " << newrow[0][j] << std::endl;
                    ++j;
                }
                else
                {
                    pos = bee_pos[i][j] + (-1*bee_Vf[i][j]*bee_timestep);
                    newrow[0][j] = pos;
                    //std::cout << " The boundary_limit was breached: " << std::endl;
                    ++j;
                }

                
            }

            //std::cout << "this is updated newrow at end: "; //Confirms that new updated row uses newrow[0][j] = pos;
            //matrixprint(newrow);
            

            
            if (checkrowduplicates(newrow)==true && i< bee_simtime)
            {
                std::cout << "NO DUPES CONTINUE AS IS" << std::endl;

                bee_pos.insert(bee_pos.end(),newrow.begin(),newrow.end()); // inserted newrow into the bottom of bee_pos
                bee_Vi.push_back(bee_Vf[i]);
            
                std::vector<std::vector<float>> temp_bee_Vf(1,std::vector<float>(initial_bee_pos[0].size(),0));

                //std::cout << "This is temp_bee_Vf: ";
                //std::cout << std::endl;
                temp_bee_Vf = randomize_velocity_matrix_values(temp_bee_Vf); // inserts random value into temp_bee_Vf so its not a 0 values vector
                //matrixprint(temp_bee_Vf);
                multiplyRowByConstant(temp_bee_Vf,0,weather_effect_input[i]);
                //std::cout << " This is temp_bee_Vf after multiplyRowByConstant: " << std::endl;
                //matrixprint(temp_bee_Vf);

                bee_Vf.insert(bee_Vf.end(),temp_bee_Vf.begin(),temp_bee_Vf.end()); // inserts temp_bee_Vf into the botom of bee_Vf for tracking

                
                
                //std::cout << "This is temp_bee_Vf: ";
                //matrixprint(temp_bee_Vf);
                std::cout << std::endl;
                ++i;
                
            }
            else
            {
                std::cout << "WE GOT DUPES, reset i: " << std::endl;
                continue;
                
            }

            
        
        }

        /*
        std::cout << " This is bee_pos after update";
        matrixprint(bee_pos);
        std::cout << std::endl;

        std::cout << " this is bee_vi after update: ";
        matrixprint(bee_Vi);
        std::cout << std::endl;

        std::cout << " this is bee_vf after update: ";
        matrixprint(bee_Vf);
        std::cout<<std::endl;
        */
        
        return bee_pos;
        
    }
    
};

class sep_coord
{
public:
    std::vector<std::vector<float>> x;
    std::vector<std::vector<float>> y;
    std::vector<std::vector<float>> z;
    
    std::vector<std::vector<float>> x_only_rows;
    std::vector<std::vector<float>> y_only_rows;
    std::vector<std::vector<float>> z_only_rows;

    

    std::vector<std::vector<float>> sep_x(std::vector<std::vector<float>> Input3DMatrix)
    {
        std::vector<std::vector<float>> x(Input3DMatrix.size(),std::vector<float>(1,0));
    
        for ( int i=0; i < Input3DMatrix.size(); ++i)
        {
            for (int j=0; j< Input3DMatrix[0].size(); j+=3)
            {
                x[i].push_back(Input3DMatrix[i][j]);

            }
            //x_only_rows.insert(x_only_rows.end(), x.begin(),x.end());
        }
        // for (const auto& row : x) {
        //     for (int val : row) {
        //         std::cout << val << " ";
        //     }
        //     std::cout << std::endl;
        // }
        std::cout << std::endl;
        return x;
    }
    
    std::vector<std::vector<float>> sep_y(std::vector<std::vector<float>> Input3DMatrix)
    {
        std::vector<std::vector<float>> y(Input3DMatrix.size(),std::vector<float>(1,0));
    
        for ( int i=0; i < Input3DMatrix.size(); ++i)
        {
            for (int j=1; j< Input3DMatrix[0].size(); j+=3)
            {
                y[i].push_back(Input3DMatrix[i][j]);

            }
            //x_only_rows.insert(x_only_rows.end(), x.begin(),x.end());
        }

        std::cout << std::endl;
        return y;
    }

    std::vector<std::vector<float>> sep_z(std::vector<std::vector<float>> Input3DMatrix)
    {
        std::vector<std::vector<float>> z(Input3DMatrix.size(),std::vector<float>(1,0));
    
        for ( int i=0; i < Input3DMatrix.size(); ++i)
        {
            for (int j=2; j< Input3DMatrix[0].size(); j+=3)
            {
                z[i].push_back(Input3DMatrix[i][j]);

            }
            //x_only_rows.insert(x_only_rows.end(), x.begin(),x.end());
        }

        std::cout << std::endl;
        return z;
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

    std::vector<float> flower_sepy(std::vector<std::vector<float>> Input3DMatrix)
    {
        std::vector<float> y;
        for (int i =0; i < Input3DMatrix.size(); ++i)
        {
            for (int j=1; j< Input3DMatrix[0].size(); j+=3)
            {
                y.push_back(Input3DMatrix[i][j]);
            }
        }
        return y;
    }

    std::vector<float> flower_sepz(std::vector<std::vector<float>> Input3DMatrix)
    {
        std::vector<float> z;
        for (int i =0; i < Input3DMatrix.size(); ++i)
        {
            for (int j=2; j< Input3DMatrix[0].size(); j+=3)
            {
                z.push_back(Input3DMatrix[i][j]);
            }
        }
        return z;
    }
    
};

std::vector<std::vector<float>> generate_flowers(int flower_num)
{
    std::random_device generator;
    float min_value = -299;
    float max_value = 299;
    int flower_number = flower_num;

    std::uniform_real_distribution<float> distribution(min_value,max_value);
    float random_number = distribution(generator);
    float rounded_number = std::round(random_number * 1000.0f) / 1000.0f;

    std::vector<std::vector<float>> flower_pos;
    

    for (int i=0; i < flower_number;++i)
    {
        flower_pos.push_back({{std::round(distribution(generator)*1000.0f)/1000.0f,
            std::round(distribution(generator)*1000.0f)/1000.0f,
            std::round(distribution(generator)*1000.0f)/1000.0f}});
    }

    return flower_pos;

}






int main()
{
    std::vector<std::vector<float>> matrix = {
        {1, 2, 3, 11, 12, 13},
        {4, 5, 6, 14, 15, 16},
        {7, 8, 9, 17, 18, 19}
    };

    
    calc_movement movement;
    std::vector<float> weather_attribute_ratio = movement.weather_attribute_list();
    std::vector<float> temperature_list = movement.temperature_list(weather_attribute_ratio);
    std::vector<std::vector<float>> data = movement.deltaX(bee_simtime,weather_attribute_ratio);
    //vectorprint(weather_attribute_ratio);

    sep_coord bee_coord;
    std::vector<std::vector<float>> xcol = bee_coord.sep_x(data);
    std::vector<std::vector<float>> ycol = bee_coord.sep_y(data);
    std::vector<std::vector<float>> zcol = bee_coord.sep_z(data);

    //std::cout << " this is data return which should be bee_pos x y z columns: " << std::endl;
    //matrixprint(xcol);
    //matrixprint(ycol);
    //matrixprint(zcol);

    std::vector<std::vector<float>> flowers = generate_flowers(24);
    std::cout << "These are flower coordinates: " << std::endl;
    matrixprint(flowers);
    std::vector<float> flower_xcol = bee_coord.flower_sepx(flowers);
    std::vector<float> flower_ycol = bee_coord.flower_sepy(flowers);
    std::vector<float> flower_zcol = bee_coord.flower_sepz(flowers);
    

    
    //std::cout << "this is weather list: "  << std::endl;
    //std::vector<float> weather_attribute_ratio = movement.weather_attribute_list();
    //std::cout << weather_attribute_ratio.size() << std::endl;
    //vectorprint(weather_attribute_ratio);

    //std::cout << "this is the temperature_list: "<< std::endl;
    //std::vector<float> temperature_list = movement.temperature_list(weather_attribute_ratio);
    //std::cout << temperature_list.size() << std::endl;
    //vectorprint(temperature_list);
    
    
    
    //this plots
    for (int frame =0; frame < data.size();++frame)
    {
        //break;
        plt::clf();
        std::string label = "Simulation Time: " + std::to_string(frame) + " Simulation Temp: " + std::to_string(temperature_list[frame]) + "F";
        plt::named_plot(label,xcol[frame],ycol[frame],"bo");
        plt::plot(xcol[0],ycol[0],"ro");
        plt::plot(flower_xcol,flower_ycol,"go");
        plt::xlim(-300,300);
        plt::ylim(-300,300);
        plt::legend();
        plt::draw();
        plt::pause(0.05);
    }
    


}

