//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 5
#define MAX_SPEED 10
#define MIN_SPEED 0
#define IP_LENGTH 16

typedef struct {
    char ip[IP_LENGTH];
    int speed;
    int distance;
} RemoteControlVehicle;

void initVehicle(RemoteControlVehicle *vehicle, const char* ip) {
    strncpy(vehicle->ip, ip, IP_LENGTH);
    vehicle->speed = MIN_SPEED;
    vehicle->distance = 0;
}

void setSpeed(RemoteControlVehicle *vehicle, int speed) {
    if (speed < MIN_SPEED || speed > MAX_SPEED) {
        printf("Invalid speed! Speed should be between %d and %d.\n", MIN_SPEED, MAX_SPEED);
        return;
    }
    vehicle->speed = speed;
    printf("Vehicle %s speed set to %d.\n", vehicle->ip, vehicle->speed);
}

void moveVehicle(RemoteControlVehicle *vehicle) {
    vehicle->distance += vehicle->speed;
    printf("Vehicle %s moved. Current distance: %d\n", vehicle->ip, vehicle->distance);
}

void displayStatus(RemoteControlVehicle *vehicle) {
    printf("Status of Vehicle %s: Speed: %d | Distance: %d\n", vehicle->ip, vehicle->speed, vehicle->distance);
}

void runSimulation(RemoteControlVehicle *vehicles, int numVehicles) {
    int rounds = 10;
    for (int round = 0; round < rounds; round++) {
        printf("\n--- Round %d ---\n", round + 1);
        for (int i = 0; i < numVehicles; i++) {
            int randomSpeed = rand() % (MAX_SPEED + 1); // Random speed between 0 and MAX_SPEED
            setSpeed(&vehicles[i], randomSpeed);
            moveVehicle(&vehicles[i]);
            displayStatus(&vehicles[i]);
        }
        sleep(1); // Simulate real time passage
    }
}

int main() {
    srand(time(NULL));
    
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    
    // Initialize vehicles with unique IPs
    char *ips[MAX_VEHICLES] = {"192.168.0.1", "192.168.0.2", "192.168.0.3", "192.168.0.4", "192.168.0.5"};
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initVehicle(&vehicles[i], ips[i]);
    }
    
    runSimulation(vehicles, MAX_VEHICLES);
    
    return 0;
}