//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define STACK_SIZE 100

// Function to print the current state of the towers
void print_towers(int n, int a[], int c[], int b[]) {
    int i;
    for (i = n; i >= 0; i--) {
        if (i < n)
            printf("Move disk %d from %s to %s\n", i + 1, a[i]? "A" : "B", c[i]? "C" : "B");
        else
            printf("Move disk %d to tower %s\n", i + 1, a[i]? "A" : "C");
    }
}

// Function to move n disks from source to destination using the buffer
void move_disks(int n, int a[], int c[], int b[]) {
    if (n == 1) {
        printf("Move disk %d from %s to %s\n", 1, a[0]? "A" : "B", c[0]? "C" : "B");
        return;
    }

    int i;
    for (i = 0; i < n - 1; i++) {
        move_disks(n - 1, a, c, b);
        if (a[n - 1])
            printf("Move disk %d from %s to %s\n", n, a[n - 1]? "A" : "C", c[n - 1]? "B" : "C");
        else
            printf("Move disk %d from %s to %s\n", n, c[n - 1]? "C" : "A", a[n - 1]? "B" : "A");
    }

    move_disks(n - 1, c, b, a);
}

// Function to solve the Tower of Hanoi problem recursively
void tower_of_hanoi(int n, int a[], int c[], int b[]) {
    int i;
    for (i = n; i >= 1; i--) {
        move_disks(i, a, c, b);
        printf("\n");
    }
}

int main(void) {
    int a[MAX_DISKS], c[MAX_DISKS], b[MAX_DISKS];
    int n;

    // Initialize the towers
    for (n = MAX_DISKS - 1; n >= 0; n--) {
        a[n] = 1;
        b[n] = 0;
        c[n] = 0;
    }

    // Solve the Tower of Hanoi problem
    printf("Solving the Tower of Hanoi problem with %d disks:\n", MAX_DISKS);
    tower_of_hanoi(MAX_DISKS, a, c, b);

    return 0;
}