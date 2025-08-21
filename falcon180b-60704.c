//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISKS 100

// Function to print the current state of the towers
void print_towers(int n, char from, char to, char aux, int top) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%c: ", 'A' + i);
        if (i == top) {
            printf("->");
        }
    }
    printf("\n");
}

// Function to move a disk from one tower to another
void move_disk(int n, char from, char to, char aux) {
    int top = 0;
    while (top < n) {
        print_towers(n, from, to, aux, top);
        if (top == n - 1) {
            printf("Move disk %d from %c to %c\n", n, from, to);
            break;
        }
        move_disk_aux(n, from, to, aux, top);
        top++;
    }
}

// Helper function for move_disk
void move_disk_aux(int n, char from, char to, char aux, int top) {
    if (top == 0) {
        printf("Move disk %d from %c to %c\n", n, from, to);
        return;
    }
    move_disk_aux(n, from, aux, to, top - 1);
    printf("Move disk %d from %c to %c\n", n, from, to);
    move_disk_aux(n, to, aux, from, top - 1);
}

// Function to solve the Tower of Hanoi problem
void tower_of_hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from, to);
        return;
    }
    tower_of_hanoi(n - 1, from, aux, to);
    move_disk(n, from, to, aux);
    tower_of_hanoi(n - 1, aux, to, from);
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    if (n < 1 || n > MAX_DISKS) {
        printf("Invalid number of disks\n");
        return 1;
    }
    tower_of_hanoi(n, 'A', 'C', 'B');
    return 0;
}