//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: intelligent
// Tower of Hanoi Problem (Intelligent Style)
#include <stdio.h>
#include <stdlib.h>

struct disk {
    int size;
    struct disk *next;
};

struct tower {
    int size;
    struct disk *top;
};

void print_tower(struct tower *tower) {
    struct disk *curr = tower->top;
    while (curr != NULL) {
        printf("%d ", curr->size);
        curr = curr->next;
    }
    printf("\n");
}

void move_disk(struct tower *src, struct tower *dest, int size) {
    // Move the top disk from src to dest
    struct disk *top = src->top;
    src->top = top->next;
    top->next = dest->top;
    dest->top = top;
}

void solve_hanoi(int num_disks, struct tower *src, struct tower *inter, struct tower *dest) {
    // Base case: If there is only one disk, move it to dest
    if (num_disks == 1) {
        move_disk(src, dest, 1);
    } else {
        // Recursive case: Move all disks except the largest one
        solve_hanoi(num_disks - 1, src, dest, inter);
        // Move the largest disk to dest
        move_disk(src, dest, num_disks);
        // Recursive case: Move all disks except the largest one
        solve_hanoi(num_disks - 1, inter, src, dest);
    }
}

int main() {
    struct tower tower1, tower2, tower3;
    struct disk disk1, disk2, disk3;

    // Initialize the towers
    tower1.size = 3;
    tower1.top = &disk1;
    tower2.size = 3;
    tower2.top = &disk2;
    tower3.size = 3;
    tower3.top = &disk3;

    // Initialize the disks
    disk1.size = 1;
    disk1.next = &disk2;
    disk2.size = 2;
    disk2.next = &disk3;
    disk3.size = 3;
    disk3.next = NULL;

    // Solve the Hanoi problem
    solve_hanoi(tower1.size, &tower1, &tower2, &tower3);

    // Print the final state of the towers
    print_tower(&tower1);
    print_tower(&tower2);
    print_tower(&tower3);

    return 0;
}