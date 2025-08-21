//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_DISKS 10
#define TOWER_A 0
#define TOWER_B 1
#define TOWER_C 2
#define DELAY 100000 // 100ms delay

void print_towers(int towers[3][MAX_DISKS]) {
    printf("Tower A:\n");
    for (int i = MAX_DISKS - 1; i >= 0; i--) {
        if (towers[TOWER_A][i]!= -1) {
            printf("%d ", towers[TOWER_A][i]);
        } else {
            printf("- ");
        }
    }
    printf("\n");

    printf("Tower B:\n");
    for (int i = MAX_DISKS - 1; i >= 0; i--) {
        if (towers[TOWER_B][i]!= -1) {
            printf("%d ", towers[TOWER_B][i]);
        } else {
            printf("- ");
        }
    }
    printf("\n");

    printf("Tower C:\n");
    for (int i = MAX_DISKS - 1; i >= 0; i--) {
        if (towers[TOWER_C][i]!= -1) {
            printf("%d ", towers[TOWER_C][i]);
        } else {
            printf("- ");
        }
    }
    printf("\n");
}

int main() {
    int towers[3][MAX_DISKS] = {{-1}, {-1}, {-1}};
    int num_disks = rand() % (MAX_DISKS + 1);
    int source = rand() % 3;
    int dest = rand() % 3;
    while (source == dest) {
        dest = rand() % 3;
    }

    printf("Number of disks: %d\n", num_disks);
    printf("Moving %d disks from tower %d to tower %d\n\n", num_disks, source, dest);

    for (int i = num_disks - 1; i >= 0; i--) {
        towers[source][i] = i;
        print_towers(towers);
        usleep(DELAY);
    }

    for (int i = 0; i < num_disks; i++) {
        int from = towers[source][i];
        int to = -1;
        for (int j = 0; j < num_disks - 1; j++) {
            if (towers[dest][j] > from) {
                to = towers[dest][j];
                break;
            }
        }
        if (to == -1) {
            towers[dest][num_disks - 1 - i] = from;
        } else {
            towers[dest][to] = from;
            towers[source][i] = -1;
        }
        print_towers(towers);
        usleep(DELAY);
    }

    printf("\nDone!\n");

    return 0;
}