//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 5
#define COMMAND_LENGTH 50
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int x;
    int y;
    int fuel;
    int battery;
    int operational;
} Vehicle;

void initialize_vehicles(Vehicle vehicles[], int count);
void display_vehicles(Vehicle vehicles[], int count);
void move_vehicle(Vehicle *vehicle, int dx, int dy);
void refuel_vehicle(Vehicle *vehicle);
void recharge_vehicle(Vehicle *vehicle);
void print_instruction();
void simulate_vehicle(Vehicle *vehicle);
void random_event(Vehicle *vehicle);

int main() {
    srand(time(NULL));
    Vehicle vehicles[MAX_VEHICLES];
    char command[COMMAND_LENGTH];
    int vehicle_count = 0;

    initialize_vehicles(vehicles, MAX_VEHICLES);
    
    while (1) {
        printf("\nEnter 'a' to add a vehicle, 'd' to display vehicles, 'm' to move a vehicle, 'q' to quit: ");
        fgets(command, COMMAND_LENGTH, stdin);

        if (command[0] == 'q') {
            break;
        } 
        else if (command[0] == 'a' && vehicle_count < MAX_VEHICLES) {
            printf("Enter vehicle name: ");
            fgets(vehicles[vehicle_count].name, NAME_LENGTH, stdin);
            vehicles[vehicle_count].name[strcspn(vehicles[vehicle_count].name, "\n")] = 0; // Remove newline
            
            vehicles[vehicle_count].x = 0;
            vehicles[vehicle_count].y = 0;
            vehicles[vehicle_count].fuel = rand() % 100 + 1; // Fuel between 1 and 100
            vehicles[vehicle_count].battery = rand() % 100 + 1; // Battery between 1 and 100
            vehicles[vehicle_count].operational = 1; // Vehicle starts operational
            
            vehicle_count++;
            printf("Vehicle '%s' added.\n", vehicles[vehicle_count - 1].name);
        }
        else if (command[0] == 'd') {
            display_vehicles(vehicles, vehicle_count);
        }
        else if (command[0] == 'm') {
            int index;
            printf("Enter vehicle index to move (0-%d): ", vehicle_count - 1);
            scanf("%d", &index);
            getchar(); // Consume the newline character left by scanf
            
            if (index < 0 || index >= vehicle_count) {
                printf("Invalid vehicle index.\n");
                continue;
            }

            printf("Enter direction of movement (dx dy): ");
            int dx, dy;
            scanf("%d %d", &dx, &dy);
            getchar(); // Consume newline
            
            move_vehicle(&vehicles[index], dx, dy);
            random_event(&vehicles[index]);
        }
        else {
            printf("Unknown command!\n");
        }
    }

    return 0;
}

void initialize_vehicles(Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        vehicles[i].operational = 0; // Mark all vehicles non-operational initially
    }
}

void display_vehicles(Vehicle vehicles[], int count) {
    printf("\nList of vehicles:\n");
    for (int i = 0; i < count; i++) {
        Vehicle v = vehicles[i];
        printf("Index: %d, Name: %s, Position: (%d, %d), Fuel: %d, Battery: %d, Operational: %s\n", 
            i, v.name, v.x, v.y, v.fuel, v.battery, v.operational ? "Yes" : "No");
    }
}

void move_vehicle(Vehicle *vehicle, int dx, int dy) {
    if (!vehicle->operational) {
        printf("Vehicle '%s' is non-operational.\n", vehicle->name);
        return;
    }

    if (vehicle->fuel <= 0) {
        printf("Vehicle '%s' is out of fuel and cannot move.\n", vehicle->name);
        return;
    }

    vehicle->x += dx;
    vehicle->y += dy;
    vehicle->fuel -= (abs(dx) + abs(dy)); // Reduce fuel based on movement
    
    if (vehicle->fuel < 0) {
        vehicle->fuel = 0; // Fuel cannot be negative
    }
    
    printf("Vehicle '%s' moved to (%d, %d). Remaining fuel: %d.\n", vehicle->name, vehicle->x, vehicle->y, vehicle->fuel);
}

void random_event(Vehicle *vehicle) {
    int event = rand() % 3; // Random event: 0 - nothing, 1 - refuel, 2 - recharge
    
    if (event == 1) {
        printf("Random event: Refueling vehicle '%s'.\n", vehicle->name);
        refuel_vehicle(vehicle);
    }
    else if (event == 2) {
        printf("Random event: Recharging vehicle '%s'.\n", vehicle->name);
        recharge_vehicle(vehicle);
    }
}

void refuel_vehicle(Vehicle *vehicle) {
    vehicle->fuel += 20; // Increase fuel by 20
    if (vehicle->fuel > 100) {
        vehicle->fuel = 100; // Max fuel limit
    }
    printf("Vehicle '%s' refueled to %d.\n", vehicle->name, vehicle->fuel);
}

void recharge_vehicle(Vehicle *vehicle) {
    vehicle->battery += 20; // Increase battery by 20
    if (vehicle->battery > 100) {
        vehicle->battery = 100; // Max battery limit
    }
    printf("Vehicle '%s' recharged to %d.\n", vehicle->name, vehicle->battery);
}