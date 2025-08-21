//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: cheerful
#include <stdio.h>

#define MAX_TOWERS 3
#define MAX_DISKS 10

int towers[MAX_TOWERS][MAX_DISKS];
int ndisks;
int moves;

void print_towers()
{
    printf("Towers: ");
    for (int i = 0; i < ndisks; i++) {
        printf(" %d", towers[0][i]);
    }
    printf("\n");
}

void move_disk(int from, int to, int via)
{
    if (from > to) {
        int tmp = from;
        from = to;
        to = tmp;
    }

    if (towers[from][to] == 0) {
        towers[from][to] = towers[to][from];
        towers[to][from] = 0;
    } else {
        towers[to][from] = towers[from][to];
        towers[from][to] = 0;
    }

    moves++;
}

void solve(int source, int dest, int via)
{
    if (ndisks == 1) {
        printf("Move disk 1 from tower %d to tower %d\n", source, dest);
        return;
    }

    if (ndisks == 2) {
        printf("Move disk 1 from tower %d to tower %d\n", source, dest);
        printf("Move disk 2 from tower %d to tower %d\n", via, dest);
        return;
    }

    solve(source, via, dest);
    move_disk(source, dest, via);
    solve(via, dest, source);
}

int main()
{
    ndisks = 5;
    printf("Tower of Hanoi with %d disks:\n", ndisks);
    printf("Source tower: 1\n");
    printf("Destination tower: 3\n");
    printf("Via tower: 2\n");

    towers[0][0] = ndisks;
    towers[1][0] = 0;
    towers[2][0] = 0;

    solve(0, 1, 2);

    printf("Moves: %d\n", moves);
    print_towers();

    return 0;
}