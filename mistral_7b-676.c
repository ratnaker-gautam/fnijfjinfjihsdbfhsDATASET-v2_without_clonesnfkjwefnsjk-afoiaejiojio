//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>

#define DISK_SIZE 10
#define TOWERS_COUNT 3
#define MIN(x, y) ((x) < (y) ? (x) : (y))

typedef struct {
    int base;
    char name[20];
} Tower;

void print_towers(Tower towers[TOWERS_COUNT]) {
    int i;
    for (i = 0; i < TOWERS_COUNT; i++) {
        printf("%s: ", towers[i].name);
        printf("[%d]", towers[i].base);
    }
    printf("\n");
}

void move_disk(int from, int to, Tower towers[TOWERS_COUNT]) {
    if (towers[from].base > 0 && towers[from].base < DISK_SIZE && towers[to].base == 0) {
        towers[to].base = towers[from].base;
        towers[from].base = 0;
    } else {
        fprintf(stderr, "Invalid move!\n");
        exit(EXIT_FAILURE);
    }
}

int hanoi(int disks, int from, int to, int aux, Tower towers[TOWERS_COUNT]) {
    if (disks > 0) {
        hanoi(disks - 1, from, aux, to, towers);
        move_disk(from, to, towers);
        print_towers(towers);
        usleep(1000000 * rand() / RAND_MAX); // add random delay to make it more interesting
        hanoi(disks - 1, aux, to, from, towers);
    }
}

int main() {
    srand(time(NULL));

    Tower towers[TOWERS_COUNT] = { { 0, "A" }, { 0, "B" }, { 0, "C" } };

    printf("Welcome to the mind-bending Tower of Hanoi game!\n");
    printf("You are given %d disks of different sizes which can be placed on top of each other only if the smaller one is placed beneath the larger one.\n", DISK_SIZE);
    printf("Your objective is to move all %d disks from tower A to tower C using tower B as an auxiliary.\n\n", DISK_SIZE);

    hanoi(DISK_SIZE, 0, 2, 1, towers);

    return 0;
}