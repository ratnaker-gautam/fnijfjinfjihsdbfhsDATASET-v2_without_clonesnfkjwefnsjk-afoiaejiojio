//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 5
#define VECHILE_NAME_LEN 50

typedef struct {
    char name[VECHILE_NAME_LEN];
    int speed;
    int position; // Position on a linear track
} RC_Vehicle;

void initialize_vehicle(RC_Vehicle *vehicle, const char *name, int speed){
    strncpy(vehicle->name, name, VECHILE_NAME_LEN);
    vehicle->speed = speed;
    vehicle->position = 0; // Start at the beginning of the track
}

void move_vehicle(RC_Vehicle *vehicle){
    vehicle->position += vehicle->speed;
}

void display_vehicle_position(const RC_Vehicle *vehicle){
    printf("%s is currently at position: %d\n", vehicle->name, vehicle->position);
}

void simulate_race(RC_Vehicle vehicles[], int n_vehicles){
    for(int lap = 0; lap < 5; lap++){
        printf("\n--- LAP %d ---\n", lap + 1);
        for(int i = 0; i < n_vehicles; i++){
            move_vehicle(&vehicles[i]);
            display_vehicle_position(&vehicles[i]);
        }
        sleep(1); // Pause for dramatic effect
    }
}

void detect_winner(RC_Vehicle vehicles[], int n_vehicles){
    int max_position = 0;
    char winner[VECHILE_NAME_LEN];

    for(int i = 0; i < n_vehicles; i++){
        if (vehicles[i].position > max_position){
            max_position = vehicles[i].position;
            strncpy(winner, vehicles[i].name, VECHILE_NAME_LEN);
        }
    }

    printf("\nThe winner is: %s with position %d!\n", winner, max_position);
}

void display_instructions(){
    printf("Welcome to the RC Vehicle Simulation!\n");
    printf("You will see a race between several remote control vehicles.\n");
    printf("Each vehicle has a speed of its own, and they will travel in a straight line.\n");
    printf("After 5 laps, the vehicle with the greatest position will be declared the winner.\n");
    printf("Let us begin the simulation!\n");
    printf("\n--------------------------------------\n");
}

int main() {
    RC_Vehicle vehicles[MAX_VEHICLES];
    
    // Setting up the vehicles
    initialize_vehicle(&vehicles[0], "Sherlock", 3);
    initialize_vehicle(&vehicles[1], "Watson", 2);
    initialize_vehicle(&vehicles[2], "Moriarty", 4);
    initialize_vehicle(&vehicles[3], "Irene", 5);
    initialize_vehicle(&vehicles[4], "Mycroft", 3);
    
    display_instructions();
    simulate_race(vehicles, MAX_VEHICLES);
    detect_winner(vehicles, MAX_VEHICLES);
    
    return 0;
}