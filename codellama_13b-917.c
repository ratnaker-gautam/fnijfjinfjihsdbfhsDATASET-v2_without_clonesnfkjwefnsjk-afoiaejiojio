//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: puzzling
/*
 * Tower of Hanoi Puzzle
 *
 * Solution:
 * - Move 1 disk from A to C
 * - Move 2 disks from A to B
 * - Move 1 disk from C to B
 * - Move 3 disks from A to C
 * - Move 1 disk from B to A
 * - Move 2 disks from B to C
 * - Move 1 disk from A to C
 *
 * Example program:
 */

#include <stdio.h>

int main() {
    int nDisks = 3;
    int nMoves = 0;
    int from, to, temp;

    // Move 1 disk from A to C
    from = 1;
    to = 3;
    temp = 2;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    // Move 2 disks from A to B
    from = 1;
    to = 2;
    temp = 3;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    // Move 1 disk from C to B
    from = 3;
    to = 2;
    temp = 1;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    // Move 3 disks from A to C
    from = 1;
    to = 3;
    temp = 2;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    // Move 1 disk from B to A
    from = 2;
    to = 1;
    temp = 3;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    // Move 2 disks from B to C
    from = 2;
    to = 3;
    temp = 1;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    // Move 1 disk from A to C
    from = 1;
    to = 3;
    temp = 2;
    nMoves++;
    printf("Move disk %d from %c to %c\n", nDisks, from + 'A' - 1, to + 'A' - 1);

    printf("Total moves: %d\n", nMoves);

    return 0;
}