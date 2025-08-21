//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_REQUESTS 100

typedef struct {
    int floor;
    bool is_served;
} Request;

typedef struct {
    int current_floor;
    int direction; // 1 for up, -1 for down, 0 for idle
    Request requests[MAX_REQUESTS];
    int request_count;
} Elevator;

void initialize_elevator(Elevator *elev) {
    elev->current_floor = 0;
    elev->direction = 0;
    elev->request_count = 0;
    for (int i = 0; i < MAX_REQUESTS; i++) {
        elev->requests[i].floor = -1;
        elev->requests[i].is_served = false;
    }
}

bool add_request(Elevator *elev, int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor request. Must be between 0 and %d.\n", MAX_FLOORS - 1);
        return false;
    }
    if (elev->request_count < MAX_REQUESTS) {
        elev->requests[elev->request_count].floor = floor;
        elev->requests[elev->request_count].is_served = false;
        elev->request_count++;
        return true;
    } else {
        printf("Maximum number of requests reached.\n");
        return false;
    }
}

void process_requests(Elevator *elev) {
    while (elev->request_count > 0) {
        int nearest = -1;
        for (int i = 0; i < elev->request_count; i++) {
            if (!elev->requests[i].is_served) {
                if (nearest == -1 || abs(elev->requests[i].floor - elev->current_floor) < abs(elev->requests[nearest].floor - elev->current_floor)) {
                    nearest = i;
                }
            }
        }

        if (nearest != -1) {
            elev->direction = (elev->requests[nearest].floor > elev->current_floor) ? 1 : -1;

            while (elev->current_floor != elev->requests[nearest].floor) {
                elev->current_floor += elev->direction;
                printf("Elevator at floor: %d\n", elev->current_floor);
                sleep(1);
            }

            elev->requests[nearest].is_served = true;
            printf("Served request for floor: %d\n", elev->requests[nearest].floor);

            // Remove served request
            for (int i = nearest; i < elev->request_count - 1; i++) {
                elev->requests[i] = elev->requests[i + 1];
            }
            elev->request_count--;
        } else {
            elev->direction = 0;
            break;
        }
    }
}

void display_menu() {
    printf("=== Elevator Simulation ===\n");
    printf("1. Request Elevator\n");
    printf("2. Process Requests\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Elevator elev;
    initialize_elevator(&elev);
    int choice, floor;

    while (true) {
        display_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input, please enter a number.\n");
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter the floor you want to go to (0-%d): ", MAX_FLOORS - 1);
                if (scanf("%d", &floor) != 1) {
                    printf("Invalid input, please enter a number.\n");
                    while (getchar() != '\n'); // Clear the input buffer
                    continue;
                }
                add_request(&elev, floor);
                break;
            case 2:
                process_requests(&elev);
                break;
            case 3:
                printf("Exiting simulation.\n");
                exit(0);
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}