//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <limits.h>

#define MAX_DISKS 100

// Function to print the current state of the towers
void print_towers(int n, char from, char to, char aux) {
    int i;
    printf("Move disk %d from %c to %c\n", n, from, to);
    for (i = 0; i < n; i++) {
        printf("%c ", 'A' + i);
    }
    printf("\n");
}

// Function to check if a move is valid
int is_valid_move(int n, int from, int to) {
    if (from >= 0 && from < n && to >= 0 && to < n && from!= to) {
        return 1;
    } else {
        return 0;
    }
}

// Function to find the minimum number of moves required to solve the problem
int min_moves(int n) {
    return (int)pow(2, n) - 1;
}

// Function to solve the Tower of Hanoi problem
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from, to);
        return;
    }
    int moves = min_moves(n);
    hanoi(n - 1, from, aux, to);
    print_towers(n, from, to, aux);
    hanoi(n - 1, aux, to, from);
}

// Main function
int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    srand(time(NULL));
    int seed = rand();
    printf("Seed: %d\n", seed);
    hanoi(n, 'A', 'C', 'B');
    return 0;
}