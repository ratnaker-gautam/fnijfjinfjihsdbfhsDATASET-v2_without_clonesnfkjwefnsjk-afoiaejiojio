//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISKS 10

//Structure to represent a disk
typedef struct {
    int size;
    char* color;
} Disk;

//Function to print the current state of the towers
void print_towers(Disk towers[3], int n) {
    printf("Current state of the towers:\n");
    for (int i = n - 1; i >= 0; i--) {
        printf("Tower %d: ", i + 1);
        for (int j = 0; j <= i; j++) {
            printf("%s ", towers[i].color);
        }
        printf("\n");
    }
}

//Function to move a disk from one peg to another
void move_disk(Disk towers[3], int from, int to, int n) {
    if (n == 1) {
        printf("Moving disk 1 from tower %d to tower %d\n", from, to);
    } else {
        move_disk(towers, from, to == 0? 2 : 0, n - 1);
        printf("Moving disk %d from tower %d to tower %d\n", n, from, to);
    }
}

//Function to check if a move is legal
int is_legal_move(Disk towers[3], int from, int to) {
    if (from < 0 || from >= MAX_DISKS || to < 0 || to >= MAX_DISKS || to == from) {
        return 0;
    }

    for (int i = 0; i < from; i++) {
        if (towers[from - i - 1].size > towers[to].size) {
            return 0;
        }
    }

    return 1;
}

//Function to solve the Tower of Hanoi problem recursively
void hanoi(Disk towers[3], int n, int from, int to, int aux) {
    if (n == 1) {
        move_disk(towers, from, to, n);
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        if (is_legal_move(towers, from, to)) {
            move_disk(towers, from, to, n);
        } else if (is_legal_move(towers, from, aux)) {
            move_disk(towers, from, aux, n);
            hanoi(towers, n - 1, aux, to, from);
        }
    }
}

int main() {
    Disk towers[3] = {{5, "red"}, {3, "green"}, {1, "blue"}};

    int n = 3;
    int from = 0;
    int to = 2;
    int aux = 1;

    printf("Initial state of the towers:\n");
    print_towers(towers, n);

    hanoi(towers, n, from, to, aux);

    printf("\nFinal state of the towers:\n");
    print_towers(towers, n);

    return 0;
}