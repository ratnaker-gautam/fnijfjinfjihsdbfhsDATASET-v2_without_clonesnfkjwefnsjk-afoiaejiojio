//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10

void print_tower(int disks[], int num_disks) {
    int i;
    for (i = 0; i < num_disks; i++) {
        printf("%d ", disks[i]);
    }
    printf("\n");
}

void move_disk(int disks[], int num_disks, int from, int to) {
    int temp = disks[from];
    disks[from] = 0;
    disks[to] = temp;
}

void solve_hanoi(int disks[], int num_disks, int from, int to) {
    if (num_disks == 1) {
        move_disk(disks, num_disks, from, to);
        print_tower(disks, num_disks);
    } else {
        int temp = rand() % 3;
        int via = (temp == from || temp == to) ? (from + 1) % 3 : temp;
        solve_hanoi(disks, num_disks - 1, from, via);
        move_disk(disks, num_disks, from, to);
        print_tower(disks, num_disks);
        solve_hanoi(disks, num_disks - 1, via, to);
    }
}

int main() {
    int disks[MAX_DISKS];
    int num_disks = 5;
    int from = 0;
    int to = 2;

    srand(time(NULL));

    for (int i = 0; i < num_disks; i++) {
        disks[i] = i + 1;
    }

    print_tower(disks, num_disks);
    solve_hanoi(disks, num_disks, from, to);

    return 0;
}