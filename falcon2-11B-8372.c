//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int floors = 10; // number of floors
    int num_people = 0; // number of people in the building
    int current_floor = 0; // current floor
    int direction = 0; // 0 = down, 1 = up
    int max_people = 4; // maximum number of people in the elevator at once

    srand(time(NULL)); // seed the random number generator

    // initialize the elevator
    for (int i = 0; i < floors; i++) {
        current_floor = i;
        printf("Floor %d\n", current_floor);
        if (rand() % 10 == 0) {
            num_people++;
        }
    }

    while (num_people > 0) {
        // check if there is an available space in the elevator
        if (num_people < max_people && (direction == 0 || current_floor == floors)) {
            printf("Entering elevator on floor %d\n", current_floor);
            direction = 1; // going up
            num_people++;
        } else if (num_people < max_people && current_floor == 0) {
            printf("Entering elevator on floor %d\n", current_floor);
            direction = 0; // going down
            num_people++;
        } else {
            printf("No available space in the elevator\n");
        }

        // move the elevator
        if (direction == 0) {
            current_floor--;
        } else {
            current_floor++;
        }
        printf("Moving to floor %d\n", current_floor);

        // check if anyone wants to leave the elevator
        int people_leaving = rand() % 3;
        if (people_leaving == 0) {
            printf("Person %d leaving elevator\n", num_people - 1);
            num_people--;
        }

        // check if anyone wants to press a button
        int button_pressed = rand() % 10;
        if (button_pressed == 0) {
            printf("Person %d pressing floor %d button\n", num_people, rand() % floors);
            current_floor = rand() % floors;
        }
    }

    printf("Elevator simulation complete\n");

    return 0;
}