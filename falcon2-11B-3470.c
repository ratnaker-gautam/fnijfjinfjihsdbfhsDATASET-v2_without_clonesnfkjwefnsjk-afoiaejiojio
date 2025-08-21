//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int floor1 = rand() % 10 + 1;
    int floor2 = rand() % 10 + 1;
    int floor3 = rand() % 10 + 1;
    int floor4 = rand() % 10 + 1;
    int floor5 = rand() % 10 + 1;

    printf("Floor 1: %d\n", floor1);
    printf("Floor 2: %d\n", floor2);
    printf("Floor 3: %d\n", floor3);
    printf("Floor 4: %d\n", floor4);
    printf("Floor 5: %d\n", floor5);

    while (1) {
        int direction = rand() % 4 + 1;

        if (direction == 1) {
            printf("Elevator moves up to floor %d\n", floor1);
            floor1++;
        } else if (direction == 2) {
            printf("Elevator moves up to floor %d\n", floor2);
            floor2++;
        } else if (direction == 3) {
            printf("Elevator moves up to floor %d\n", floor3);
            floor3++;
        } else {
            printf("Elevator moves up to floor %d\n", floor4);
            floor4++;
        }

        if (floor1 > 5) floor1 = 1;
        if (floor2 > 5) floor2 = 1;
        if (floor3 > 5) floor3 = 1;
        if (floor4 > 5) floor4 = 1;
        if (floor5 > 5) floor5 = 1;

        if (floor1 == floor2 && floor2 == floor3 && floor3 == floor4 && floor4 == floor5) {
            printf("Elevator stops on floor %d\n", floor1);
            break;
        }

        printf("Elevator moves down to floor %d\n", floor1);
        floor1--;

        printf("Elevator moves down to floor %d\n", floor2);
        floor2--;

        printf("Elevator moves down to floor %d\n", floor3);
        floor3--;

        printf("Elevator moves down to floor %d\n", floor4);
        floor4--;

        printf("Elevator moves down to floor %d\n", floor5);
        floor5--;
    }

    return 0;
}