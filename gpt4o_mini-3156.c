//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int battery_level;
    int speed;
    int position;
} RemoteControlVehicle;

void initialize_vehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, NAME_LENGTH);
    vehicle->battery_level = 100; // Battery levels from 0 to 100
    vehicle->speed = 0; //  Speed in units per second
    vehicle->position = 0; // Initial position
}

void display_vehicle_status(RemoteControlVehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Battery Level: %d%%\n", vehicle->battery_level);
    printf("Speed: %d units/s\n", vehicle->speed);
    printf("Position: %d units\n", vehicle->position);
}

void move_vehicle(RemoteControlVehicle *vehicle) {
    if (vehicle->battery_level > 0) {
        vehicle->position += vehicle->speed;
        vehicle->battery_level -= vehicle->speed * 0.1; // Battery drains as per speed
        if(vehicle->battery_level < 0)
            vehicle->battery_level = 0;
        printf("%s is moving. New position: %d units.\n", vehicle->name, vehicle->position);
    } else {
        printf("%s has no battery left to move!\n", vehicle->name);
    }
}

void adjust_speed(RemoteControlVehicle *vehicle, int new_speed) {
    if (new_speed >= 0 && new_speed <= 10) { // Speed limit at 10
        vehicle->speed = new_speed;
        printf("Speed of %s adjusted to %d units/s.\n", vehicle->name, vehicle->speed);
    } else {
        printf("Invalid speed. Must be between 0 and 10 units/s.\n");
    }
}

void recharge_vehicle(RemoteControlVehicle *vehicle) {
    vehicle->battery_level = 100;
    printf("%s is fully recharged!\n", vehicle->name);
}

void display_menu() {
    printf("\n--- Remote Control Vehicle Simulator ---\n");
    printf("1. Display Vehicle Status\n");
    printf("2. Move Vehicle\n");
    printf("3. Adjust Speed\n");
    printf("4. Recharge Battery\n");
    printf("5. Exit\n");
    printf("----------------------------------------\n");
}

int main(void) {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;

    // Initialize vehicles
    initialize_vehicle(&vehicles[vehicle_count++], "Robo Racer");
    initialize_vehicle(&vehicles[vehicle_count++], "Speed Demon");
    
    int choice, vehicle_index;
    int speed_input;

    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                for (int i = 0; i < vehicle_count; i++) {
                    display_vehicle_status(&vehicles[i]);
                }
                break;
            case 2:
                printf("Select vehicle (0 to %d): ", vehicle_count - 1);
                scanf("%d", &vehicle_index);
                if (vehicle_index >= 0 && vehicle_index < vehicle_count) {
                    move_vehicle(&vehicles[vehicle_index]);
                } else {
                    printf("Invalid vehicle index!\n");
                }
                break;
            case 3:
                printf("Select vehicle (0 to %d): ", vehicle_count - 1);
                scanf("%d", &vehicle_index);
                if (vehicle_index >= 0 && vehicle_index < vehicle_count) {
                    printf("Enter new speed (0 to 10): ");
                    scanf("%d", &speed_input);
                    adjust_speed(&vehicles[vehicle_index], speed_input);
                } else {
                    printf("Invalid vehicle index!\n");
                }
                break;
            case 4:
                printf("Select vehicle (0 to %d): ", vehicle_count - 1);
                scanf("%d", &vehicle_index);
                if (vehicle_index >= 0 && vehicle_index < vehicle_count) {
                    recharge_vehicle(&vehicles[vehicle_index]);
                } else {
                    printf("Invalid vehicle index!\n");
                }
                break;
            case 5:
                printf("Exiting simulator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
        
        usleep(500000); // Sleep for half a second for better user experience.
    }

    return 0;
}