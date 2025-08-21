//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: modular
#include <stdio.h>

//Defining the structure of a vehicle
typedef struct vehicle{
    int speed;
    int direction;
}Vehicle;

//Function to initialize the vehicle
Vehicle initVehicle(){
    Vehicle v;
    v.speed = 0;
    v.direction = 0;
    return v;
}

//Function to accelerate the vehicle
void accelerate(Vehicle* v){
    v->speed += 10;
}

//Function to decelerate the vehicle
void decelerate(Vehicle* v){
    v->speed -= 10;
}

//Function to turn the vehicle left
void turnLeft(Vehicle* v){
    v->direction -= 10;
}

//Function to turn the vehicle right
void turnRight(Vehicle* v){
    v->direction += 10;
}

//Function to display the current state of the vehicle
void displayVehicle(Vehicle v){
    printf("Speed: %d\n", v.speed);
    printf("Direction: %d\n", v.direction);
}

int main(){
    //Initializing the vehicle
    Vehicle v = initVehicle();
    
    //Displaying the initial state of the vehicle
    printf("Initial state of the vehicle:\n");
    displayVehicle(v);
    
    //Accelerating the vehicle
    printf("Accelerating the vehicle...\n");
    accelerate(&v);
    displayVehicle(v);
    
    //Decelerating the vehicle
    printf("Decelerating the vehicle...\n");
    decelerate(&v);
    displayVehicle(v);
    
    //Turning the vehicle left
    printf("Turning the vehicle left...\n");
    turnLeft(&v);
    displayVehicle(v);
    
    //Turning the vehicle right
    printf("Turning the vehicle right...\n");
    turnRight(&v);
    displayVehicle(v);
    
    return 0;
}