//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int num_floors = rand() % 101 + 1;
    int num_elevators = rand() % 11 + 1;
    int num_people = rand() % 101 + 1;

    printf("Welcome to the surreal elevator simulation!\n");
    printf("There are %d floors, %d elevators, and %d people.\n", num_floors, num_elevators, num_people);

    int elevators[num_elevators];
    for (int i = 0; i < num_elevators; i++) {
        elevators[i] = rand() % num_floors + 1;
        printf("Elevator %d starts at floor %d.\n", i + 1, elevators[i]);
    }

    int people[num_people];
    for (int i = 0; i < num_people; i++) {
        people[i] = rand() % num_floors + 1;
        printf("Person %d wants to go to floor %d.\n", i + 1, people[i]);
    }

    int current_floor = 1;
    while (1) {
        for (int i = 0; i < num_elevators; i++) {
            if (elevators[i] == current_floor) {
                printf("Elevator %d arrives at floor %d.\n", i + 1, current_floor);
            }
        }

        for (int i = 0; i < num_people; i++) {
            if (people[i] == current_floor) {
                printf("Person %d enters the elevator.\n", i + 1);
            }
        }

        int destination_floor = rand() % num_floors + 1;
        printf("The elevator goes to floor %d.\n", destination_floor);

        current_floor = destination_floor;

        for (int i = 0; i < num_people; i++) {
            if (people[i] == current_floor) {
                printf("Person %d exits the elevator.\n", i + 1);
            }
        }
    }

    return 0;
}