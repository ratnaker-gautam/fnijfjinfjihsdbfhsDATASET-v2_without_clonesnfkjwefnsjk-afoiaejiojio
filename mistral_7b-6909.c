//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#define DISK_SIZE 10
#define NUM_DISKS 10
#define TOWER_A 1
#define TOWER_B 2
#define TOWER_C 3
#define MIN(x, y) ((x) < (y) ? (x) : (y))
typedef struct {
    int disk;
    int tower;
} move;
move moves[NUM_DISKS * 3];
int disks[NUM_DISKS];
int top_a = 0;
int top_b = 0;
int top_c = 0;
void hanoi(int num_disks, int source, int dest, int aux);
void print_towers();
int main() {
    int i;
    for (i = 0; i < NUM_DISKS; i++) {
        disks[i] = i + 1;
    }
    hanoi(NUM_DISKS, TOWER_A, TOWER_C, TOWER_B);
    print_towers();
    return 0;
}
void hanoi(int num_disks, int source, int dest, int aux) {
    if (num_disks > 0) {
        hanoi(num_disks - 1, source, aux, dest);
        moves[top_c++] = (move){disks[--top_a], TOWER_C};
        printf("Moved disk %d from tower %d to tower %d.\n", disks[top_a], source, dest);
        hanoi(num_disks - 1, aux, dest, source);
    }
}
void print_towers() {
    int i;
    printf("\nFinal configuration of the towers:\n");
    printf("Tower A: ");
    for (i = 0; i < top_a; i++) {
        printf("Disk %d ", disks[i]);
    }
    printf("\n");
    printf("Tower B: ");
    for (i = 0; i < top_b; i++) {
        printf("Disk %d ", disks[top_a + i]);
    }
    printf("\n");
    printf("Tower C: ");
    for (i = 0; i < top_c; i++) {
        printf("Disk %d ", moves[i].disk);
    }
    printf("\n");
}