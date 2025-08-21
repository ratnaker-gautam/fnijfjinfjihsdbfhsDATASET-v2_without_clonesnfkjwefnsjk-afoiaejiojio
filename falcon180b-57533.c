//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 100

// Function to print the current state of the towers
void print_towers(int n, char from, char to, char aux) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%c: ", 'A' + i);
        if (i == n - 1)
            printf("%c\n", from);
        else
            printf("%c -> ", from);
    }
    printf("%c\n", to);
    if (aux!= '\0') {
        printf("%c: ", aux);
        if (n == 1)
            printf("%c\n", to);
        else
            printf("%c -> ", to);
    }
}

// Function to check if a move is valid
int is_valid_move(int n, char from, char to, char aux) {
    if (from == to || from == '\0' || to == '\0' || aux == '\0')
        return 0;
    if (n == 1)
        return 1;
    if (from == 'A' || from == 'C' || to == 'A' || to == 'C')
        return 0;
    return 1;
}

// Function to move a disk from one tower to another
void move_disk(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("Moving disk 1 from %c to %c\n", from, to);
        return;
    }
    move_disk(n - 1, from, aux, to);
    printf("Moving disk %d from %c to %c\n", n, from, to);
    move_disk(n - 1, aux, to, from);
}

// Function to solve the Tower of Hanoi problem
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        move_disk(n, from, to, aux);
        return;
    }
    hanoi(n - 1, from, aux, to);
    move_disk(n, from, to, aux);
    hanoi(n - 1, aux, to, from);
}

// Main function
int main() {
    int n;
    srand(time(NULL));
    n = rand() % MAX_DISKS + 1;
    printf("Solving Tower of Hanoi with %d disks...\n", n);
    hanoi(n, 'A', 'C', 'B');
    return 0;
}