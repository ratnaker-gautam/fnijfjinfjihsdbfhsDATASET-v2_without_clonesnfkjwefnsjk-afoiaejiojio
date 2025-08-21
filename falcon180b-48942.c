//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define PI 3.14159
#define G 6.67e-11

typedef struct{
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double mass;
}Planet;

void initPlanets(Planet* planets,int numPlanets){
    srand(time(NULL));
    for(int i=0;i<numPlanets;i++){
        planets[i].x = rand()%1000;
        planets[i].y = rand()%1000;
        planets[i].z = rand()%1000;
        planets[i].mass = rand()%1000;
    }
}

void printPlanets(Planet* planets,int numPlanets){
    for(int i=0;i<numPlanets;i++){
        printf("Planet %d: Mass = %.2f kg, Position = (%.2f, %.2f, %.2f)\n",i+1,planets[i].mass,planets[i].x,planets[i].y,planets[i].z);
    }
}

void calcForces(Planet* planets,int numPlanets){
    for(int i=0;i<numPlanets;i++){
        for(int j=i+1;j<numPlanets;j++){
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double force = G * planets[i].mass * planets[j].mass / (r*r);
            planets[i].vx -= force*dx/r;
            planets[i].vy -= force*dy/r;
            planets[i].vz -= force*dz/r;
            planets[j].vx += force*dx/r;
            planets[j].vy += force*dy/r;
            planets[j].vz += force*dz/r;
        }
    }
}

void updatePositions(Planet* planets,double dt,int numPlanets){
    for(int i=0;i<numPlanets;i++){
        planets[i].x += planets[i].vx*dt;
        planets[i].y += planets[i].vy*dt;
        planets[i].z += planets[i].vz*dt;
    }
}

int main(){
    int numPlanets = 8;
    Planet planets[numPlanets];
    initPlanets(planets,numPlanets);
    printPlanets(planets,numPlanets);
    while(1){
        calcForces(planets,numPlanets);
        updatePositions(planets,0.01,numPlanets);
    }
    return 0;
}