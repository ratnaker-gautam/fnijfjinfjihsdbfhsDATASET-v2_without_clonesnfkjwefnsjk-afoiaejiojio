//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define SIMULATION_TIME 1000

struct Elevator {
    int current_floor;
    int destination_floor;
    int passengers;
};

struct Floor {
    int waiting_passengers;
};

struct Elevator elevators[NUM_ELEVATORS];
struct Floor floors[NUM_FLOORS];

void initialize_simulation() {
    srand(time(NULL));

    for (int i = 0; i < NUM_FLOORS; i++) {
        floors[i].waiting_passengers = 0;
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].passengers = 0;
    }
}

void generate_passengers() {
    int num_passengers = rand() % 10;

    for (int i = 0; i < num_passengers; i++) {
        int floor = rand() % NUM_FLOORS;
        floors[floor].waiting_passengers++;
    }
}

void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        if (elevators[i].destination_floor == -1) {
            // Find the closest floor with waiting passengers
            int closest_floor = -1;
            int min_distance = NUM_FLOORS;
            for (int j = 0; j < NUM_FLOORS; j++) {
                int distance = abs(j - elevators[i].current_floor);
                if (distance < min_distance && floors[j].waiting_passengers > 0) {
                    min_distance = distance;
                    closest_floor = j;
                }
            }

            // If no waiting passengers, idle the elevator
            if (closest_floor == -1) {
                continue;
            }

            elevators[i].destination_floor = closest_floor;
        }

        // Move the elevator towards its destination
        if (elevators[i].current_floor < elevators[i].destination_floor) {
            elevators[i].current_floor++;
        } else if (elevators[i].current_floor > elevators[i].destination_floor) {
            elevators[i].current_floor--;
        }

        // Load and unload passengers
        if (elevators[i].current_floor == elevators[i].destination_floor) {
            elevators[i].passengers += floors[elevators[i].current_floor].waiting_passengers;
            floors[elevators[i].current_floor].waiting_passengers = 0;

            // Find the next destination floor
            int next_floor = -1;
            int min_distance = NUM_FLOORS;
            for (int j = 0; j < NUM_FLOORS; j++) {
                int distance = abs(j - elevators[i].current_floor);
                if (distance < min_distance && elevators[i].passengers > 0) {
                    min_distance = distance;
                    next_floor = j;
                }
            }

            elevators[i].destination_floor = next_floor;
        }
    }
}

void print_statistics() {
    // Calculate average waiting time
    int total_waiting_time = 0;
    int total_passengers = 0;
    for (int i = 0; i < NUM_FLOORS; i++) {
        total_waiting_time += floors[i].waiting_passengers * i;
        total_passengers += floors[i].waiting_passengers;
    }
    float average_waiting_time = (float)total_waiting_time / total_passengers;

    // Calculate average elevator utilization
    int total_elevator_time = 0;
    int total_passengers_carried = 0;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        total_elevator_time += SIMULATION_TIME;
        total_passengers_carried += elevators[i].passengers;
    }
    float average_elevator_utilization = (float)total_passengers_carried / total_elevator_time;

    // Print statistics
    printf("Average waiting time: %.2f seconds\n", average_waiting_time);
    printf("Average elevator utilization: %.2f%%\n", average_elevator_utilization * 100);
}

int main() {
    initialize_simulation();

    for (int i = 0; i < SIMULATION_TIME; i++) {
        generate_passengers();
        move_elevators();
    }

    print_statistics();

    return 0;
}