//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>

#define DISK_COUNT 10
#define TOWER_A "A"
#define TOWER_B "B"
#define TOWER_C "C"
#define SPACE ' '
#define MIN_MOVE 1
#define MAX_MOVE 100
#define MIN_DISK 1
#define MAX_DISK DISK_COUNT

typedef struct {
    char name;
    int height;
} tower;

void print_towers(tower towers[3]) {
    int i;
    printf("\nCurrent state of the towers:\n");
    printf("\nTower %c: ", TOWER_A);
    for (i = 0; i < MAX_DISK; i++)
        printf("%c%d%s", i + 'A', towers[0].height > i ? towers[0].height - i : SPACE, i == MAX_DISK - 1 ? "\n" : " ");
    printf("\nTower %c: ", TOWER_B);
    for (i = 0; i < MAX_DISK; i++)
        printf("%c%d%s", i + 'A', towers[1].height > i ? towers[1].height - i : SPACE, i == MAX_DISK - 1 ? "\n" : " ");
    printf("\nTower %c: ", TOWER_C);
    for (i = 0; i < MAX_DISK; i++)
        printf("%c%d%s", i + 'A', towers[2].height > i ? towers[2].height - i : SPACE, i == MAX_DISK - 1 ? "\n" : " ");
}

int is_valid_move(tower towers[3], int from, int to, int disk) {
    return towers[from].height >= disk && towers[to].height < disk && (from != to);
}

void move_disk(tower *from, tower *to, int disk) {
    if (from->height > disk)
        from->height -= disk;
    to->height += disk;
}

void hanoi(tower towers[3], int source, int target, int disk) {
    if (disk > 0) {
        hanoi(towers, source, 6 - source - target, disk - 1);
        move_disk(&towers[source], &towers[target], disk);
        print_towers(towers);
        usleep(1000000 / (2 * disk)); // sleep longer for larger disks
        hanoi(towers, 6 - source - target, target, disk - 1);
    }
}

int main() {
    srand(time(NULL));
    tower towers[3] = {TOWER_A, MAX_DISK, TOWER_B, 0, TOWER_C, 0};
    int moves = 0;

    while (MAX_DISK > 1) {
        int from = rand() % 3;
        int to = rand() % 3;
        int disk = rand() % (MAX_DISK / 2) + MIN_DISK;

        if (is_valid_move(towers, from, to, disk)) {
            move_disk(&towers[from], &towers[to], disk);
            moves++;
        } else {
            printf("Invalid move! Disks on tower %c cannot be moved to tower %c with disk %d.\n", from + 'A', to + 'A', disk);
            usleep(100000);
        }
    }

    printf("Congratulations! You have solved the Tower of Hanoi problem in %d moves.\n", moves);

    return 0;
}