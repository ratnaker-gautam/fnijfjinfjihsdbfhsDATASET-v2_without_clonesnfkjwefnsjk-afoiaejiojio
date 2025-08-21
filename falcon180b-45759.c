//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: standalone
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define PI 3.14159265358979323846

//Structure for a drone
typedef struct drone{
    double x,y,z;
    double vx,vy,vz;
    double ax,ay,az;
}Drone;

//Function to initialize a drone
void initDrone(Drone *d){
    d->x=0;
    d->y=0;
    d->z=0;
    d->vx=0;
    d->vy=0;
    d->vz=0;
    d->ax=0;
    d->ay=0;
    d->az=0;
}

//Function to move the drone forward
void moveForward(Drone *d,double distance){
    double dx=distance*cos(d->z);
    double dy=distance*sin(d->z);
    d->x+=dx;
    d->y+=dy;
    d->z+=distance*sin(d->z)/cos(d->z);
}

//Function to turn the drone left
void turnLeft(Drone *d,double angle){
    d->z+=angle;
    if(d->z>2*PI) d->z-=2*PI;
}

//Function to turn the drone right
void turnRight(Drone *d,double angle){
    d->z-=angle;
    if(d->z<-PI) d->z+=2*PI;
}

//Function to update the drone's position and velocity
void updateDrone(Drone *d,double dt){
    d->vx+=d->ax*dt;
    d->vy+=d->ay*dt;
    d->vz+=d->az*dt;
    d->x+=d->vx*dt;
    d->y+=d->vy*dt;
    d->z+=d->vz*dt;
}

//Function to control the drone using the keyboard
void controlDrone(Drone *d){
    char c;
    while(1){
        c=getchar();
        if(c=='w'){
            moveForward(d,1);
        }else if(c=='s'){
            moveForward(d,-1);
        }else if(c=='a'){
            turnLeft(d,0.1);
        }else if(c=='d'){
            turnRight(d,0.1);
        }
    }
}

int main(){
    Drone d;
    initDrone(&d);
    controlDrone(&d);
    return 0;
}