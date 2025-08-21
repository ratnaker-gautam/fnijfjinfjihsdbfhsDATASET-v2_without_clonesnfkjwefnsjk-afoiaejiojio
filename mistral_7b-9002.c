//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define DISK_COUNT 10
#define SOURCE_TOWER 'A'
#define DEST_TOWER 'C'
#define AUX_TOWER 'B'

typedef struct {
    int index;
    char tower;
} TowerStack;

void hanoi(int n, char from_rod, char to_rod, char aux_rod) {
    if (n > 0) {
        TowerStack stacks[3];

        for (int i = 0; i < 3; i++) {
            stacks[i].index = -1;
            stacks[i].tower = i + 'A';
        }

        int start = from_rod - 'A';
        int end = to_rod - 'A';
        int aux = aux_rod - 'A';

        // Move n - 1 disks from source rod to aux rod, so they are out of the way
        hanoi(n - 1, start, aux, end);

        // Move the nth disk from source rod to destination rod
        printf("Move disk %d from rod %c to rod %c\n", n, from_rod, to_rod);
        fflush(stdout);
        usleep(100000); // Sleep for a short time to make the output visible

        // Move the n - 1 disks that we left on aux rod to the destination rod
        hanoi(n - 1, aux, end, start);
    }
}

int main() {
    printf("*********************************************\n");
    printf("*                                           *\n");
    printf("*   Welcome to the Brave Tower of Hanoi!      *\n");
    printf("*                                           *\n");
    printf("*********************************************\n");
    printf("\n");

    hanoi(DISK_COUNT, SOURCE_TOWER, DEST_TOWER, AUX_TOWER);

    return 0;
}