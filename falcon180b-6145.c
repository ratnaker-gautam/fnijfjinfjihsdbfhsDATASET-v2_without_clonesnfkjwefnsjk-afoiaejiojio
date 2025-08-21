//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define INTERSECTION_SIZE 3
#define MAX_WAIT_TIME 10

int main() {
    int intersection[INTERSECTION_SIZE];
    int i, j, state = RED;

    for (i = 0; i < INTERSECTION_SIZE; i++) {
        intersection[i] = RED;
    }

    while (1) {
        system("clear");
        printf("Intersection:\n");
        for (i = 0; i < INTERSECTION_SIZE; i++) {
            switch (intersection[i]) {
                case RED:
                    printf("X ");
                    break;
                case YELLOW:
                    printf("- ");
                    break;
                case GREEN:
                    printf("O ");
                    break;
            }
        }
        printf("\n");

        switch (state) {
            case RED:
                for (i = 0; i < INTERSECTION_SIZE; i++) {
                    intersection[i] = GREEN;
                }
                state = GREEN;
                break;
            case YELLOW:
                for (i = 0; i < INTERSECTION_SIZE; i++) {
                    intersection[i] = RED;
                }
                state = RED;
                break;
            case GREEN:
                for (i = 0; i < INTERSECTION_SIZE; i++) {
                    intersection[i] = YELLOW;
                }
                state = YELLOW;
                break;
        }

        for (i = 0; i < INTERSECTION_SIZE; i++) {
            switch (intersection[i]) {
                case RED:
                    printf("X ");
                    break;
                case YELLOW:
                    printf("- ");
                    break;
                case GREEN:
                    printf("O ");
                    break;
            }
        }
        printf("\n");

        sleep(1);
    }

    return 0;
}