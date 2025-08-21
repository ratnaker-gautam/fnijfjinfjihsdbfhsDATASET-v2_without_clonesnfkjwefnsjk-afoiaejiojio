//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_VEHICLES 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float position; // Simulates the distance traveled by the vehicle
    float speed;    // Speed of the vehicle
    bool is_moving; // State of the vehicle (moving or stationary)
} Vehicle;

void initialize_vehicle(Vehicle *v, const char *name, float speed) {
    strncpy(v->name, name, MAX_NAME_LENGTH);
    v->position = 0.0;
    v->speed = speed;
    v->is_moving = false;
}

void start_vehicle(Vehicle *v) {
    v->is_moving = true;
    printf("%s started moving at speed %.2f units.\n", v->name, v->speed);
}

void stop_vehicle(Vehicle *v) {
    v->is_moving = false;
    printf("%s stopped.\n", v->name);
}

void update_vehicle(Vehicle *v, float time) {
    if (v->is_moving) {
        v->position += v->speed * time;
    }
}

void display_vehicle_status(const Vehicle *v) {
    printf("Status of %s:\n", v->name);
    printf("  Position: %.2f units\n", v->position);
    printf("  Speed: %.2f units\n", v->speed);
    printf("  Is Moving: %s\n", v->is_moving ? "Yes" : "No");
}

void display_all_vehicles(const Vehicle *vehicles, int count) {
    for (int i = 0; i < count; i++) {
        display_vehicle_status(&vehicles[i]);
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;

    // Initialize vehicles
    initialize_vehicle(&vehicles[vehicle_count++], "Car", 10.0);
    initialize_vehicle(&vehicles[vehicle_count++], "Truck", 5.0);
    initialize_vehicle(&vehicles[vehicle_count++], "Bike", 15.0);
    initialize_vehicle(&vehicles[vehicle_count++], "Drone", 8.0);
    initialize_vehicle(&vehicles[vehicle_count++], "Boat", 4.0);

    char command;
    float time_interval;

    while (true) {
        printf("\nEnter command (s: start, p: stop, u: update, d: display, q: quit): ");
        scanf(" %c", &command);

        switch (command) {
            case 's': // Start a vehicle
                printf("Select vehicle (0 - %d): ", vehicle_count - 1);
                int start_index;
                scanf("%d", &start_index);
                if (start_index >= 0 && start_index < vehicle_count) {
                    start_vehicle(&vehicles[start_index]);
                } else {
                    printf("Invalid vehicle index.\n");
                }
                break;

            case 'p': // Stop a vehicle
                printf("Select vehicle (0 - %d): ", vehicle_count - 1);
                int stop_index;
                scanf("%d", &stop_index);
                if (stop_index >= 0 && stop_index < vehicle_count) {
                    stop_vehicle(&vehicles[stop_index]);
                } else {
                    printf("Invalid vehicle index.\n");
                }
                break;
            
            case 'u': // Update vehicle position
                printf("Enter time interval for update (in seconds): ");
                scanf("%f", &time_interval);
                for (int i = 0; i < vehicle_count; i++) {
                    update_vehicle(&vehicles[i], time_interval);
                }
                break;

            case 'd': // Display all vehicles
                display_all_vehicles(vehicles, vehicle_count);
                break;

            case 'q': // Quit the program
                printf("Exiting the simulation.\n");
                exit(0);
                break;

            default:
                printf("Invalid command. Please use 's', 'p', 'u', 'd', or 'q'.\n");
        }
    }

    return 0;
}