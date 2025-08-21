//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_VEHICLES 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    double position;
    double speed;
    int running;
    pthread_t thread_id;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

void* vehicle_control(void* arg) {
    Vehicle* vehicle = (Vehicle*)arg;

    while (vehicle->running) {
        vehicle->position += vehicle->speed;
        printf("%s is at position: %.2f\n", vehicle->name, vehicle->position);
        sleep(1);  // Simulate the time taken for the vehicle to move
    }

    return NULL;
}

void start_vehicle(int index) {
    vehicles[index].running = 1;
    pthread_create(&vehicles[index].thread_id, NULL, vehicle_control, &vehicles[index]);
}

void stop_vehicle(int index) {
    vehicles[index].running = 0;
    pthread_join(vehicles[index].thread_id, NULL);
}

void display_menu() {
    printf("\nRemote Control Vehicle Simulation\n");
    printf("1. Start Vehicle\n");
    printf("2. Stop Vehicle\n");
    printf("3. Show Vehicle Status\n");
    printf("4. Set Vehicle Speed\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

void show_vehicle_status() {
    printf("\nVehicle Status Report:\n");
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (vehicles[i].running) {
            printf("Vehicle %s: Running, Position: %.2f, Speed: %.2f\n",
                   vehicles[i].name, vehicles[i].position, vehicles[i].speed);
        } else {
            printf("Vehicle %s: Stopped, Position: %.2f, Speed: %.2f\n",
                   vehicles[i].name, vehicles[i].position, vehicles[i].speed);
        }
    }
}

void set_vehicle_speed(int index, double speed) {
    if (index < 0 || index >= MAX_VEHICLES) {
        printf("Invalid vehicle index\n");
        return;
    }
    vehicles[index].speed = speed;
    printf("Set speed of %s to %.2f\n", vehicles[index].name, speed);
}

int main() {
    // Initialize vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        snprintf(vehicles[i].name, MAX_NAME_LENGTH, "Vehicle_%d", i + 1);
        vehicles[i].position = 0.0;
        vehicles[i].speed = 0.0;
        vehicles[i].running = 0;
    }

    int option, vehicle_index;
    double speed;

    while (1) {
        display_menu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter vehicle index (0-%d): ", MAX_VEHICLES - 1);
                scanf("%d", &vehicle_index);
                if (vehicle_index >= 0 && vehicle_index < MAX_VEHICLES && !vehicles[vehicle_index].running) {
                    start_vehicle(vehicle_index);
                    printf("%s started.\n", vehicles[vehicle_index].name);
                } else {
                    printf("Vehicle is already running or invalid index!\n");
                }
                break;

            case 2:
                printf("Enter vehicle index (0-%d): ", MAX_VEHICLES - 1);
                scanf("%d", &vehicle_index);
                if (vehicle_index >= 0 && vehicle_index < MAX_VEHICLES && vehicles[vehicle_index].running) {
                    stop_vehicle(vehicle_index);
                    printf("%s stopped.\n", vehicles[vehicle_index].name);
                } else {
                    printf("Vehicle is already stopped or invalid index!\n");
                }
                break;

            case 3:
                show_vehicle_status();
                break;

            case 4:
                printf("Enter vehicle index (0-%d): ", MAX_VEHICLES - 1);
                scanf("%d", &vehicle_index);
                printf("Enter speed: ");
                scanf("%lf", &speed);
                set_vehicle_speed(vehicle_index, speed);
                break;

            case 5:
                for (int i = 0; i < MAX_VEHICLES; i++) {
                    if (vehicles[i].running) {
                        stop_vehicle(i);  // Ensure all vehicles are stopped before exit
                    }
                }
                printf("Exiting application.\n");
                exit(0);

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}