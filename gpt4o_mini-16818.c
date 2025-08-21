//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdbool.h>

#define MAX_VEHICLES 5

typedef struct Vehicle {
    int id;
    char direction[10];
    bool moving;
    pthread_t thread_id;
} Vehicle;

void* control_vehicle(void* arg) {
    Vehicle* vehicle = (Vehicle*)arg;
    while (vehicle->moving) {
        printf("Vehicle %d is moving %s...\n", vehicle->id, vehicle->direction);
        sleep(1);
    }
    printf("Vehicle %d has stopped.\n", vehicle->id);
    return NULL;
}

void start_vehicle(Vehicle* vehicle, const char* direction) {
    strcpy(vehicle->direction, direction);
    vehicle->moving = true;
    pthread_create(&vehicle->thread_id, NULL, control_vehicle, vehicle);
}

void stop_vehicle(Vehicle* vehicle) {
    vehicle->moving = false;
    pthread_join(vehicle->thread_id, NULL);
}

void print_menu() {
    printf("Remote Control Vehicle Simulation\n");
    printf("1. Start Vehicle\n");
    printf("2. Stop Vehicle\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].moving = false;
    }

    while (true) {
        print_menu();
        int choice, vehicle_id;
        scanf("%d", &choice);

        if (choice == 3) {
            printf("Exiting the simulation...\n");
            break;
        }

        if (choice == 1) {
            printf("Enter vehicle ID (1-%d): ", MAX_VEHICLES);
            scanf("%d", &vehicle_id);
            if (vehicle_id < 1 || vehicle_id > MAX_VEHICLES || vehicles[vehicle_id - 1].moving) {
                printf("Invalid vehicle ID or vehicle is already moving.\n");
                continue;
            }

            char direction[10];
            printf("Enter direction (forward/backward): ");
            scanf("%s", direction);
            start_vehicle(&vehicles[vehicle_id - 1], direction);
        } else if (choice == 2) {
            printf("Enter vehicle ID (1-%d): ", MAX_VEHICLES);
            scanf("%d", &vehicle_id);
            if (vehicle_id < 1 || vehicle_id > MAX_VEHICLES || !vehicles[vehicle_id - 1].moving) {
                printf("Invalid vehicle ID or vehicle is not moving.\n");
                continue;
            }

            stop_vehicle(&vehicles[vehicle_id - 1]);
        } else {
            printf("Invalid option. Please choose again.\n");
        }
    }

    // Stop any running vehicles before exiting
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (vehicles[i].moving) {
            stop_vehicle(&vehicles[i]);
        }
    }

    return 0;
}