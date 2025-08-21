//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: minimalist
/*
 * Tower of Hanoi problem example program
 * Minimalist style
 */

#include <stdio.h>

int main() {
    int n = 3; // number of disks
    int from = 1, to = 2, temp = 3; // tower positions
    char disk = 'A'; // disk label

    // print initial state
    printf("Initial state:\n");
    printf("Tower %d: ", from);
    for (int i = n; i >= 1; i--) {
        printf("%c ", disk);
        disk++;
    }
    printf("\n");

    // move disks from first tower to second tower
    while (n > 0) {
        printf("Move disk %c from tower %d to tower %d\n", disk, from, to);
        printf("Tower %d: ", from);
        for (int i = n - 1; i >= 1; i--) {
            printf("%c ", disk + i);
        }
        printf("\n");
        printf("Tower %d: ", to);
        for (int i = n; i >= 1; i--) {
            printf("%c ", disk);
        }
        printf("\n");
        n--;
    }

    // print final state
    printf("Final state:\n");
    printf("Tower %d: ", from);
    for (int i = 1; i <= n; i++) {
        printf("%c ", disk);
    }
    printf("\n");
    printf("Tower %d: ", to);
    for (int i = 1; i <= n; i++) {
        printf("%c ", disk + i);
    }
    printf("\n");

    return 0;
}