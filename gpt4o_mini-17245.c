//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float speed;         // speed of the vehicle
    float position;      // position on a linear track
    int is_active;       // status of the vehicle
} Vehicle;

// Function declarations
void initialize_vehicle(Vehicle *v, const char *name, float speed);
void display_vehicle_status(Vehicle *v);
void move_vehicle(Vehicle *v, float time);
void stop_vehicle(Vehicle *v);
void list_all_vehicles(Vehicle vehicles[], int count);

// Main function
int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;
    char command[100];
    
    while (1) {
        printf("\nRemote Control Vehicle Simulator\n");
        printf("Commands:\n");
        printf("1. Add Vehicle\n");
        printf("2. Move Vehicle\n");
        printf("3. Stop Vehicle\n");
        printf("4. Display Vehicle Status\n");
        printf("5. List All Vehicles\n");
        printf("6. Exit\n");
        printf("Enter Command: ");
        fgets(command, sizeof(command), stdin);
        
        int cmd = atoi(command);
        switch (cmd) {
            case 1: {  // Add Vehicle
                if (vehicle_count < MAX_VEHICLES) {
                    char name[NAME_LENGTH];
                    float speed;

                    printf("Enter Vehicle Name: ");
                    fgets(name, NAME_LENGTH, stdin);
                    name[strcspn(name, "\n")] = '\0'; // Remove newline character

                    printf("Enter Speed (m/s): ");
                    fgets(command, sizeof(command), stdin);
                    speed = atof(command);

                    initialize_vehicle(&vehicles[vehicle_count], name, speed);
                    vehicle_count++;
                } else {
                    printf("Maximum vehicle limit reached!\n");
                }
                break;
            }
            case 2: {  // Move Vehicle
                int index;
                float time;
                
                printf("Enter Vehicle Index to Move (0 - %d): ", vehicle_count - 1);
                fgets(command, sizeof(command), stdin);
                index = atoi(command);
                
                if (index >= 0 && index < vehicle_count) {
                    printf("Enter Time Duration (seconds): ");
                    fgets(command, sizeof(command), stdin);
                    time = atof(command);
                    
                    move_vehicle(&vehicles[index], time);
                } else {
                    printf("Invalid Vehicle Index!\n");
                }
                break;
            }
            case 3: {  // Stop Vehicle
                int index;
                
                printf("Enter Vehicle Index to Stop (0 - %d): ", vehicle_count - 1);
                fgets(command, sizeof(command), stdin);
                index = atoi(command);
                
                if (index >= 0 && index < vehicle_count) {
                    stop_vehicle(&vehicles[index]);
                } else {
                    printf("Invalid Vehicle Index!\n");
                }
                break;
            }
            case 4: {  // Display Vehicle Status
                int index;

                printf("Enter Vehicle Index to Display Status (0 - %d): ", vehicle_count - 1);
                fgets(command, sizeof(command), stdin);
                index = atoi(command);

                if (index >= 0 && index < vehicle_count) {
                    display_vehicle_status(&vehicles[index]);
                } else {
                    printf("Invalid Vehicle Index!\n");
                }
                break;
            }
            case 5: {  // List All Vehicles
                list_all_vehicles(vehicles, vehicle_count);
                break;
            }
            case 6: {  // Exit
                printf("Exiting the simulator. Goodbye!\n");
                exit(0);
            }
            default:
                printf("Invalid Command! Try again.\n");
        }
    }

    return 0;
}

// Function to initialize a vehicle
void initialize_vehicle(Vehicle *v, const char *name, float speed) {
    strcpy(v->name, name);
    v->speed = speed;
    v->position = 0.0;
    v->is_active = 1;  // Vehicle starts as active
    printf("Vehicle '%s' has been added with speed %.2f m/s.\n", name, speed);
}

// Function to display the status of a vehicle
void display_vehicle_status(Vehicle *v) {
    printf("--------------------------------------------------\n");
    printf("Vehicle Name: %s\n", v->name);
    printf("Speed: %.2f m/s\n", v->speed);
    printf("Position: %.2f meters\n", v->position);
    printf("Status: %s\n", v->is_active ? "Active" : "Stopped");
    printf("--------------------------------------------------\n");
}

// Function to move a vehicle for a specified time duration
void move_vehicle(Vehicle *v, float time) {
    if (v->is_active) {
        v->position += v->speed * time;
        printf("Vehicle '%s' moved %.2f meters in %.2f seconds.\n", v->name, v->speed * time, time);
    } else {
        printf("Vehicle '%s' is stopped. Start it before moving.\n", v->name);
    }
}

// Function to stop the vehicle
void stop_vehicle(Vehicle *v) {
    v->is_active = 0;  // Set vehicle as inactive
    printf("Vehicle '%s' has been stopped.\n", v->name);
}

// Function to list all vehicles
void list_all_vehicles(Vehicle vehicles[], int count) {
    printf("Listing all vehicles:\n");
    for (int i = 0; i < count; i++) {
        printf("Index: %d, Name: %s, Speed: %.2f m/s, Position: %.2f m, Status: %s\n",
               i, vehicles[i].name, vehicles[i].speed, vehicles[i].position,
               vehicles[i].is_active ? "Active" : "Stopped");
    }
}