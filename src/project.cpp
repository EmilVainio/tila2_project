#include <iostream>
#include <fstream>
// #include <mdspan>
#include <vector>
#include <cmath>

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
    
    std::ofstream teksti("miau.txt");

    double masss = 1988400*std::pow(10, 24); //kg
    double massj = 1.898125*std::pow(10, 27); // kg

    std::vector<double> poss = {0, 0, 0}; // kilometriä

    std::vector<double> vels = {0, 0, 0}; // km/s

    std::vector<double> posj = {816363000, 0, 0}; // kilometriä

    std::vector<double> velj = {0, 12.44, 0}; // km/s

    std::vector<double> accj = acceleration(posj, poss, masss); //km/s^2

    std::vector<double> accs = acceleration(poss, posj, massj); //km/s^2

    int n = 8*std::pow(10, 6);  // askeleiden määrä

    double dt = 60;  // sekuntia
    teksti << poss[0] << "\t" << poss[1] << "\t" << posj[0] << "\t" << posj[1];
    for (int i = 0; i < n; i++){

        posj = position(posj, velj, accj, dt);
        poss = position(poss, vels, accs, dt);
        
        std::vector<double> temp_accj = accj;
        accj = acceleration(posj, poss, masss);
        std::vector<double> temp_accs = accs;
        accs = acceleration(poss, posj, massj);

        velj = velocity(velj, temp_accj, accj, dt);
        vels = velocity(vels, temp_accs, accs, dt);

        if (i % 10000 == 0){
            teksti << "\n" << poss[0] << "\t" << poss[1] << "\t" << posj[0] << "\t" << posj[1];
        }
    }

}