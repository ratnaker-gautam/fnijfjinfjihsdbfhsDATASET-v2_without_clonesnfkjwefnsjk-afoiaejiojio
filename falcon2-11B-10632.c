//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int floors[11];
    int floor;
    int i;
    int j;
    int k;
    int lobby = 0;
    int top = 10;
    int queue[11];
    int n;

    srand(time(0));

    for (i = 0; i <= top; i++) {
        floors[i] = i;
    }

    printf("Lobby = %d\n", lobby);
    printf("Top Floor = %d\n", top);

    printf("Initializing queue with %d and %d\n", lobby, top);

    for (i = 0; i < 11; i++) {
        queue[i] = 0;
    }

    queue[0] = lobby;
    queue[1] = top;

    printf("Initial queue: ");
    for (i = 0; i < 11; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");

    for (;;) {
        printf("Floor = %d\n", queue[0]);

        if (queue[0] == lobby) {
            floor = rand() % (top - lobby + 1) + lobby;
            printf("Going to floor %d\n", floor);
            queue[0] = floor;
        } else if (queue[0] == top) {
            printf("Done!\n");
            break;
        } else {
            if (queue[0] == floors[queue[1]]) {
                floor = rand() % (top - floors[queue[1]] + 1) + floors[queue[1]];
                printf("Going to floor %d\n", floor);
                queue[1] = floor;
            } else {
                queue[1]++;
            }
        }
    }

    return 0;
}