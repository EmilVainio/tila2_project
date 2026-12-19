#include <cmath>
#include <vector>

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
