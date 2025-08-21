//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_DISKS 4
#define MAX_MOVES 10000

void move_disk(int from_peg, int to_peg, int n) {
    if (n == 1) {
        printf("Move disk %d from peg %d to peg %d.\n", 1, from_peg, to_peg);
        return;
    }
    move_disk(from_peg, (from_peg + 1) % 3, 1);
    printf("Move disk %d from peg %d to peg %d.\n", n, from_peg, to_peg);
    move_disk((to_peg + 1) % 3, to_peg, 1);
}

int main() {
    int from_peg = 1, to_peg = 3, n = NUM_DISKS;
    srand(time(NULL));
    int moves[MAX_MOVES];
    int move_count = 0;
    int move_index = 0;

    while (move_index < MAX_MOVES) {
        int random_peg = rand() % 3;
        if (random_peg == from_peg || random_peg == to_peg) {
            continue;
        }
        move_disk(from_peg, random_peg, n);
        moves[move_index] = random_peg;
        move_count++;
        if (move_count == 3 * n - 1) {
            move_index++;
        }
    }

    printf("Total number of moves: %d\n", move_count);
    printf("Moves:\n");
    for (int i = 0; i < MAX_MOVES; i++) {
        if (i < move_count) {
            printf("%d ", moves[i]);
        } else {
            printf("   ");
        }
    }
    printf("\n");

    return 0;
}