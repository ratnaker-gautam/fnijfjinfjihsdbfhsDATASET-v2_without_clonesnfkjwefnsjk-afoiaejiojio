//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int id;
    int current_floor;
    int target_floor;
    int direction;
    int speed;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
int floor_requests[NUM_FLOORS];

void initialize_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].id = i + 1;
        elevators[i].current_floor = 1;
        elevators[i].target_floor = 1;
        elevators[i].direction = 1;
        elevators[i].speed = 1;
    }
}

void add_floor_request(int floor) {
    int i;
    for (i = 0; i < NUM_FLOORS; i++) {
        if (floor_requests[i] == 0) {
            floor_requests[i] = floor;
            break;
        }
    }
}

void move_elevators() {
    int i;
    for (i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].target_floor!= elevators[i].current_floor) {
            if (elevators[i].direction == 1) {
                elevators[i].current_floor++;
            } else {
                elevators[i].current_floor--;
            }
        }
    }
}

void process_floor_requests() {
    int i;
    for (i = 0; i < NUM_FLOORS; i++) {
        if (floor_requests[i]!= 0) {
            int elevator_id = -1;
            int min_distance = 100;
            int j;
            for (j = 0; j < NUM_ELEVATORS; j++) {
                if (elevators[j].current_floor == floor_requests[i]) {
                    int distance = abs(elevators[j].current_floor - i);
                    if (distance < min_distance) {
                        elevator_id = j;
                        min_distance = distance;
                    }
                }
            }
            if (elevator_id!= -1) {
                elevators[elevator_id].target_floor = i;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_elevators();
    int choice;
    while (1) {
        printf("Elevator Simulation\n");
        printf("1. Add floor request\n");
        printf("2. Remove floor request\n");
        printf("3. Move elevators\n");
        printf("4. Process floor requests\n");
        printf("5. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            int floor;
            printf("Enter floor number: ");
            scanf("%d", &floor);
            add_floor_request(floor);
            break;
        case 2:
            int remove_floor;
            printf("Enter floor number to remove request: ");
            scanf("%d", &remove_floor);
            floor_requests[remove_floor - 1] = 0;
            break;
        case 3:
            move_elevators();
            break;
        case 4:
            process_floor_requests();
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}