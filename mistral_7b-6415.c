//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define DISK_COUNT 10
#define SOURCE_PILE 'A'
#define DEST_PILE 'C'
#define AUX_PILE 'B'

typedef struct {
    char pile;
    int top;
} tower;

tower towers[3] = {
    {SOURCE_PILE, DISK_COUNT},
    {AUX_PILE, 0},
    {DEST_PILE, 0}
};

void print_towers() {
    int i;
    for (i = 0; i < 3; i++) {
        printf("Tower %c: ", towers[i].pile);
        for (int j = towers[i].top; j > 0; j--) {
            printf(" %d ", j);
        }
        printf("\n");
    }
}

void hanoi(int n, char source, char aux, char dest) {
    if (n > 0) {
        hanoi(n - 1, source, dest, aux);
        printf("Move disk %d from tower %c to tower %c.\n", n, source, dest);
        towers[dest].top++;
        towers[source].top--;
        towers[source].pile = towers[source].pile < 'a' + DISK_COUNT ? towers[source].pile + 1 : 'A';
        print_towers();
        sleep(1);
        hanoi(n - 1, aux, source, dest);
    }
}

int main() {
    srand(time(NULL));
    printf("Tower of Hanoi Problem Solver\n");
    printf("Source pile: %c\n", SOURCE_PILE);
    printf("Aux pile: %c\n", AUX_PILE);
    printf("Destination pile: %c\n", DEST_PILE);
    printf("Number of disks: %d\n", DISK_COUNT);
    printf("\nInitial state:\n");
    print_towers();

    hanoi(DISK_COUNT, SOURCE_PILE, AUX_PILE, DEST_PILE);

    return 0;
}