//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: light-weight
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define G 6.674e-11 //gravitational constant

//structure for planets
struct planet{
    char name[20];
    double mass;
    double radius;
    double distance;
    double velocity;
    double acceleration;
};

//function to calculate gravitational force
double gravity(double m1,double m2,double r){
    return G*m1*m2/pow(r,2);
}

//function to calculate distance travelled by planet in one orbit
double orbitdistance(double v,double r){
    return 2*3.14159*r*v;
}

//function to update planet's position and velocity
void updateplanet(struct planet* p,double dt){
    p->velocity += p->acceleration*dt;
    p->distance += p->velocity*dt;
}

//main function
int main(){
    int i;
    struct planet planets[9] = {{"Mercury",0.330e24,2.4397e6,5.7909e10},
                                {"Venus",4.869e24,6.0518e6,1.082e9},
                                {"Earth",5.976e24,6.371e6,1.496e9},
                                {"Mars",6.421e23,3.389e6,2.279e9},
                                {"Jupiter",1.898e27,6.991e7,5.204e9},
                                {"Saturn",5.684e26,6.056e7,9.582e9},
                                {"Uranus",8.686e25,2.555e7,19.182e9},
                                {"Neptune",1.024e26,2.474e7,30.069e9},
                                {"Pluto",1.309e22,1.185e6,39.481e9}};
    double dt = 86400; //one day
    for(i=0;i<9;i++){
        printf("%s : ",planets[i].name);
        printf("Mass = %e kg\n",planets[i].mass);
        printf("Radius = %e m\n",planets[i].radius);
        printf("Distance from Sun = %e m\n",planets[i].distance);
        printf("Orbital Velocity = %e m/s\n\n",planets[i].velocity);
    }
    system("pause");
    return 0;
}