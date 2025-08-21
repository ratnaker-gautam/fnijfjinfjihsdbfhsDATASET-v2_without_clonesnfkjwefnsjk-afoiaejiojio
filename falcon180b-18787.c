//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define N 3

// Function to print the elements of the tower
void print_tower(int tower[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", tower[i]);
    }
    printf("\n");
}

// Function to check if the move is valid
int is_valid_move(int from, int to, int n) {
    if (from < 0 || from >= n || to < 0 || to >= n || from == to) {
        return 0;
    }
    return 1;
}

// Function to move the disk from source to destination
void move_disk(int tower[], int n, int from, int to) {
    if (is_valid_move(from, to, n)) {
        int temp = tower[from];
        tower[from] = tower[to];
        tower[to] = temp;
    }
}

// Function to solve the tower of hanoi problem
void tower_of_hanoi(int tower[], int n, int from, int to, int aux) {
    if (n == 1) {
        move_disk(tower, n, from, to);
        print_tower(tower, n);
    } else {
        tower_of_hanoi(tower, n - 1, from, aux, to);
        move_disk(tower, n, from, to);
        tower_of_hanoi(tower, n - 1, aux, to, from);
    }
}

// Main function to run the program
int main() {
    int tower[N] = {1, 2, 3};
    int n = N;
    int from = 0;
    int to = 2;
    int aux = 1;
    printf("Initial state of the tower:\n");
    print_tower(tower, n);
    tower_of_hanoi(tower, n, from, to, aux);
    printf("Final state of the tower:\n");
    print_tower(tower, n);
    return 0;
}