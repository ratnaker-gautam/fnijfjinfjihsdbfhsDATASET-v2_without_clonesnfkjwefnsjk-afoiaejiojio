//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISKS 10

typedef struct {
    int num_disks;
    int* disks;
} Tower;

void push_disk(Tower* tower, int disk) {
    tower->disks = realloc(tower->disks, (tower->num_disks + 1) * sizeof(int));
    tower->disks[tower->num_disks] = disk;
    tower->num_disks++;
}

void print_tower(Tower* tower) {
    for (int i = 0; i < tower->num_disks; i++) {
        printf("%d ", tower->disks[i]);
    }
    printf("\n");
}

int main() {
    Tower from, to, temp;
    int num_disks;
    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);
    from.num_disks = num_disks;
    from.disks = malloc(num_disks * sizeof(int));
    for (int i = num_disks - 1; i >= 0; i--) {
        printf("Enter disk %d: ", i + 1);
        scanf("%d", &from.disks[i]);
    }
    printf("Enter the number of moves: ");
    scanf("%d", &num_disks);
    to.num_disks = num_disks;
    to.disks = malloc(num_disks * sizeof(int));
    for (int i = 0; i < num_disks; i++) {
        to.disks[i] = -1;
    }
    temp.num_disks = 0;
    temp.disks = NULL;
    hanoi(from, to, temp, num_disks);
    return 0;
}

void hanoi(Tower from, Tower to, Tower temp, int num_disks) {
    if (num_disks == 1) {
        push_disk(&to, from.disks[0]);
        return;
    }
    hanoi(from, temp, to, num_disks - 1);
    push_disk(&to, from.disks[num_disks - 1]);
    hanoi(temp, to, from, num_disks - 1);
}