//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_SIZE 10
#define INITIAL_FUEL 100

//Structure for Vehicles
typedef struct vehicle{
    char name[50];
    int fuel;
    int speed;
    int location;
    int direction;
}vehicle;

//Function for creating new Vehicles
void create_vehicle(vehicle *v, char name[], int fuel){
    strcpy(v->name, name);
    v->fuel = fuel;
    v->speed = 0;
    v->location = 0;
    v->direction = 1;
}

//Function for moving Vehicles
void move_vehicle(vehicle *v){
    if(v->speed == 0){
        printf("%s is not moving.\n", v->name);
    }
    else{
        printf("%s is moving at %d km/h in %s direction.\n", v->name, v->speed, v->direction == 1? "forward" : "reverse");
    }
}

//Function for changing speed of Vehicles
void change_speed(vehicle *v, int speed){
    v->speed = speed;
}

//Function for changing direction of Vehicles
void change_direction(vehicle *v){
    v->direction = v->direction == 1? -1 : 1;
}

//Function for refueling Vehicles
void refuel_vehicle(vehicle *v, int fuel){
    v->fuel += fuel;
    if(v->fuel > INITIAL_FUEL){
        v->fuel = INITIAL_FUEL;
    }
}

//Function for checking if Vehicles need refueling
int need_refuel(vehicle *v){
    return v->fuel <= 0;
}

//Function for main simulation loop
void simulation_loop(vehicle vehicles[], int size){
    srand(time(0));
    int i;
    for(i=0;i<size;i++){
        if(need_refuel(&vehicles[i])){
            printf("%s needs refueling.\n", vehicles[i].name);
        }
        else{
            int speed = rand() % 11;
            if(speed > 0){
                change_speed(&vehicles[i], speed);
            }
            int direction = rand() % 2;
            if(direction == 1){
                change_direction(&vehicles[i]);
            }
            move_vehicle(&vehicles[i]);
        }
    }
}

int main(){
    vehicle vehicles[MAX_SIZE];
    int size = 0;

    //Creating new Vehicles
    create_vehicle(&vehicles[size], "Car 1", 50);
    size++;
    create_vehicle(&vehicles[size], "Car 2", 75);
    size++;
    create_vehicle(&vehicles[size], "Car 3", 100);
    size++;

    //Main simulation loop
    simulation_loop(vehicles, size);

    return 0;
}