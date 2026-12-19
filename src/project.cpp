#include <iostream>
#include <fstream>
#include <mdspan>
#include <vector>
#include <cmath>
#include <string>
#include "verlet.h"

int main(){
    
    std::ifstream file("planet_data.txt"); // Loading planets data 
    int k;
    file >> k;
    std::cout << k << "\n";

    std::vector<double> temp (k*5*3);
    auto data = std::mdspan(temp.data(), k, 5, 3); // Creating empty k*5*3 mdspan  
    
    int i = 0;
    std::string word;
    
    while (file >> word){
        
        if (word != "/"){
            
            // Sorting the datas to right spots into the mdspan.
            
            if (i%7 > 0 && i%7 < 4){
                // std::cout << (i-i%7)/7 << "\t" << 1 << "\t" << i%7-1;
                data[(i-i%7)/7, 1, i%7-1] = std::stod(word);
                
            } else if (i%7 > 3){
                // std::cout << (i-i%7)/7 << "\t" << 2 << "\t" << i%7-4;
                data[(i-i%7)/7, 2, i%7-4] = std::stod(word);
            } else {
                // std::cout << (i-i%7)/7 << "\t" << 0 << "\t" << i%7;
                data[(i-i%7)/7, 0, i%7] = std::stod(word);
            }
            // std::cout << "\t"  << test <<"\n";
            i++;
        }
        
    }


    // Calculating the accelerations of t=0
    for (int i = 0; i < k; i++){
        for (int h = 0; h < k; h++){
            if (h != i){
                std::vector<double> tempacc = acceleration(
                    {data[i,1,0], data[i,1,1], data[i,1,2]}, 
                    {data[h,1,0], data[h,1,1], data[h,1,2]}, 
                    data[h, 0, 0]);

                for (int m = 0; m < 3; m++){data[i,3,m] += tempacc[m];}
  
            }
        }
    }



    int n = std::pow(10, 4);  // step amount

    double dt = 5000;          // timestep length

    int q = 10000;               // how often data gets added to the file

    // n = 11.862*365*24*3600/dt; // uncomment to run the simulation for leght of one Jupiter year



    std::ofstream teksti("orbit_coords.xyz"); // Creating and loading xyz file for the calculated coordinates

    int ani = 0;

    int orbits = 1;

    for (int i = 0; i < n; i++){ 
        
        for (int j = 0; j < k; j++){  // Loop for every planet
            
            std::vector<double> temppos = position( // Temporary vectors made from mdspan indices. Couldn't think of a cleaner solution with time running short.
                {data[j,1,0], data[j,1,1], data[j,1,2]},
                {data[j,2,0], data[j,2,1], data[j,2,2]},
                {data[j,3,0], data[j,3,1], data[j,3,2]}, 
                dt);
            
            // // Uncomment only to calculate planets orbiting periods!!!
             
            // if (data[orbits,1,1] < 0 && j==orbits && temppos[1] > 0){
            //     std::cout << orbits <<" plantet's orbit period: " << i*dt/(3600*24) <<"d or " << i*dt/(3600*24*365) << "yr\n";
            //     orbits++;
            // }
           
            for (int m = 0; m < 3; m++){
                data[j,4,m] = data[j,3,m];
                data[j,3,m] = 0;
                data[j,1,m] = temppos[m];
            }
            

            for (int h = 0; h < k; h++){
                if (h != j){
                    // Calculating the acceleration
                    std::vector<double> tempacc = acceleration(
                        {data[j,1,0], data[j,1,1], data[j,1,2]}, 
                        {data[h,1,0], data[h,1,1], data[h,1,2]}, 
                        data[h, 0, 0]);

                    for (int m = 0; m < 3; m++){data[j,3,m] += tempacc[m];}

                }
            }

            std::vector<double> tempvel = velocity(
                {data[j,2,0], data[j,2,1], data[j,2,2]},
                {data[j,4,0], data[j,4,1], data[j,4,2]},
                {data[j,3,0], data[j,3,1], data[j,3,2]},
                dt);
            
            for (int m = 0; m < 3; m++){data[j,2,m] = tempvel[m];}
           
        }
        // Adding every qth positional data to the file
        if (i % q == 0){
            teksti << k << "\n" << ani << "\n";
            ani++;
            for (int x = 0; x < k; x++){
                teksti <<  x << " " << data[x,1,0] << " " << data[x,1,1] << " " << data[x,1,2] << "\n";
            }   
        }
        
    }
}