//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOWER_SIZE 10
#define MAX_MOVES 1000

void print_tower(int tower[], int height) {
    for (int i = 0; i < height; i++) {
        printf("%d ", tower[i]);
    }
    printf("\n");
}

void move_disk(int tower[], int from, int to, int height) {
    if (from > to) {
        for (int i = 0; i < height; i++) {
            tower[i] = -1;
        }
        printf("Invalid move\n");
        exit(1);
    }

    if (from == to) {
        printf("No move required\n");
        return;
    }

    if (from == 0) {
        printf("Move disk 1 from rod 0 to rod %d\n", to);
    } else if (to == 0) {
        printf("Move disk %d from rod %d to rod 0\n", from, from - 1);
    } else {
        printf("Move disk %d from rod %d to rod %d\n", from, from, to);
    }

    for (int i = 0; i < height; i++) {
        if (tower[i] == from) {
            tower[i] = to;
        }
    }
}

void play_game(int tower[], int moves) {
    srand(time(NULL));
    int from, to;
    for (int i = 0; i < moves; i++) {
        from = rand() % TOWER_SIZE;
        to = rand() % TOWER_SIZE;
        while (to == from) {
            to = rand() % TOWER_SIZE;
        }
        move_disk(tower, from, to, TOWER_SIZE);
    }
}

int main() {
    int tower[TOWER_SIZE];
    for (int i = 0; i < TOWER_SIZE; i++) {
        tower[i] = -1;
    }

    int moves = rand() % MAX_MOVES + 1;
    printf("Number of moves required: %d\n", moves);

    play_game(tower, moves);

    printf("Final state of the tower:\n");
    print_tower(tower, TOWER_SIZE);

    return 0;
}