//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define DISKS 6
#define SOURCE 1
#define AUX 2
#define DEST 3

typedef struct {
    int id;
    char name;
} Disk;

void print_disks(int source, int aux, int dest) {
    printf("\n\n*** The Enchanted Tower of Hanoi ***\n\n");
    printf("Source: %d\n", source);
    printf("Auxiliary: %d\n", aux);
    printf("Destination: %d\n", dest);
    printf("Disks:\n");

    for (int i = 1; i <= DISKS; ++i) {
        printf(" %c", 'A' + i);
        Disk disk = {i, 'A' + i};
        printf(" %s\n", disk.name);
        if (i != DISKS)
            printf("->");
    }
}

void hanoi(int n, int source, int aux, int dest) {
    if (n > 0) {
        hanoi(n - 1, source, dest, aux);
        print_disks(source, aux, dest);
        usleep(100000 * n);
        hanoi(n - 1, aux, dest, source);
    }
}

int main() {
    srand(time(NULL));

    int source = SOURCE;
    int aux = AUX;
    int dest = DEST;

    int n = rand() % 6 + 1;

    printf("Mystic Towers of Hanoi: %d disks to move.\n\n", n);
    hanoi(n, source, aux, dest);

    return EXIT_SUCCESS;
}