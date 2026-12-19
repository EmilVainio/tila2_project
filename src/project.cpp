#include <iostream>
#include <fstream>
#include <mdspan>
#include <vector>
#include <cmath>
#include <string>

std::vector<double> acceleration(std::vector<double> pos1, std::vector<double> pos2, double mass2){
    
    double gc = 6.67430*std::pow(10, -20); // km^3*kg^-1*s^-2

    double d_32 = std::pow((pos2[0]-pos1[0])*(pos2[0]-pos1[0])+(pos2[1]-pos1[1])*(pos2[1]-pos1[1])+(pos2[2]-pos1[2])*(pos2[2]-pos1[2]), 1.5); // r^3

    double Fd = gc*mass2/d_32;
    
    return {Fd*(pos2[0]-pos1[0]), Fd*(pos2[1]-pos1[1]), Fd*(pos2[2]-pos1[2])};
}

std::vector<double> position(std::vector<double> x, std::vector<double> v, std::vector<double> a, double t){
    return {x[0]+v[0]*t+0.5*a[0]*t*t, x[1]+v[1]*t+0.5*a[1]*t*t, x[2]+v[2]*t+0.5*a[2]*t*t};
}

std::vector<double> velocity(std::vector<double> v, std::vector<double> a0, std::vector<double> a1, double t){
    return {v[0]+0.5*(a0[0]+a1[0])*t, v[1]+0.5*(a0[1]+a1[1])*t, v[2]+0.5*(a0[2]+a1[2])*t};
}


int main(){
    
    std::ifstream miau("data.txt");
    int k;
    miau >> k;
    std::cout << k << "\n";

    std::vector<double> temp (k*5*3);
    auto data = std::mdspan(temp.data(), k, 5, 3);
    
    int i = 0;
    std::string test;
    while (miau >> test){
        if (test != "/"){
            
            if (i%7 > 0 && i%7 < 4){
                // std::cout << (i-i%7)/7 << "\t" << 1 << "\t" << i%7-1;
                data[(i-i%7)/7, 1, i%7-1] = std::stod(test);
                
            } else if (i%7 > 3){
                // std::cout << (i-i%7)/7 << "\t" << 2 << "\t" << i%7-4;
                data[(i-i%7)/7, 2, i%7-4] = std::stod(test);
            } else {
                // std::cout << (i-i%7)/7 << "\t" << 0 << "\t" << i%7;
                data[(i-i%7)/7, 0, i%7] = std::stod(test);
            }
            // std::cout << "\t"  << test <<"\n";
            i++;
        }
        
    }



    for (int i = 0; i < k; i++){
        for (int h = 0; h < k; h++){
            if (h != i){
                std::vector<double> tempacc = acceleration({data[i,1,0], data[i,1,1], data[i,1,2]}, {data[h,1,0], data[h,1,1], data[h,1,2]}, data[h, 0, 0]);
                for (int m = 0; m < 3; m++){data[i,3,m] += tempacc[m];}
  
            }
        }
    }



    std::ofstream teksti("miau.txt");

    // double masss = 1988400*std::pow(10, 24); //kg
    // double massj = 1.898125*std::pow(10, 27); // kg

    // std::vector<double> poss = {0, 0, 0}; // kilometriä

    // std::vector<double> vels = {0, 0, 0}; // km/s

    // std::vector<double> posj = {816363000, 0, 0}; // kilometriä

    // std::vector<double> velj = {0, 12.44, 0}; // km/s

    // std::vector<double> accj = acceleration(posj, poss, masss); //km/s^2

    // std::vector<double> accs = acceleration(poss, posj, massj); //km/s^2

    int n = 5*std::pow(10, 5);  // askeleiden määrä

    double dt = 800;  // sekuntia

    for (int i = 0; i < n; i++){
        

        for (int j = 0; j < k; j++){
            
            std::vector<double> temppos = position(
                {data[j,1,0], data[j,1,1], data[j,1,2]},
                {data[j,2,0], data[j,2,1], data[j,2,2]},
                {data[j,3,0], data[j,3,1], data[j,3,2]}, 
                dt);
            
           
            for (int m = 0; m < 3; m++){
                data[j,4,m] = data[j,3,m];
                data[j,3,m] = 0;
                data[j,1,m] = temppos[m];
            }
            

            for (int h = 0; h < k; h++){
                if (h != j){
                    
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

        if (i % 10000 == 0){
            for (int x = 0; x < k; x++){

                teksti << data[x,1,0] << "\t" << data[x,1,1] << "\t" << data[x,1,2] << "\t/";
            }
            teksti << "\n";
        }



        
    }

}