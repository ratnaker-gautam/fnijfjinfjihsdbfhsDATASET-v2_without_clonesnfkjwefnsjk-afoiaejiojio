//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5
#define MAX_REQUESTS 50

typedef struct {
    int floor;
    int direction;
} request_t;

typedef struct {
    int id;
    int floor;
    int direction;
} elevator_t;

elevator_t elevators[MAX_ELEVATORS];
request_t requests[MAX_REQUESTS];
int num_elevators;
int num_requests;

void init_elevators() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].floor = rand() % MAX_FLOORS;
        elevators[i].direction = rand() % 2;
    }
    num_elevators = MAX_ELEVATORS;
}

void add_request(int floor, int direction) {
    if (num_requests >= MAX_REQUESTS) {
        printf("Too many requests\n");
        return;
    }
    request_t* req = &requests[num_requests];
    req->floor = floor;
    req->direction = direction;
    num_requests++;
}

void process_requests() {
    for (int i = 0; i < num_requests; i++) {
        request_t* req = &requests[i];
        for (int j = 0; j < num_elevators; j++) {
            elevator_t* elev = &elevators[j];
            if (elev->floor == req->floor && elev->direction == req->direction) {
                elev->direction =!elev->direction;
                break;
            }
        }
    }
}

void move_elevators() {
    for (int i = 0; i < num_elevators; i++) {
        elevator_t* elev = &elevators[i];
        if (elev->direction == 0) {
            elev->floor++;
        } else {
            elev->floor--;
        }
        if (elev->floor < 0) {
            elev->floor = MAX_FLOORS - 1;
        } else if (elev->floor >= MAX_FLOORS) {
            elev->floor = 0;
        }
    }
}

int main() {
    init_elevators();
    int choice;
    while (1) {
        printf("\n1. Add request\n2. Process requests\n3. Move elevators\n4. Quit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            int floor, direction;
            printf("Enter floor and direction (0 or 1): ");
            scanf("%d %d", &floor, &direction);
            add_request(floor, direction);
            break;
        case 2:
            process_requests();
            break;
        case 3:
            move_elevators();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}