//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: puzzling
#include <stdio.h>

int main() {
    int n = 3; // number of disks
    char source = 'A'; // source rod
    char destination = 'B'; // destination rod
    char temp = 'C'; // temp rod

    // Print the initial state of the towers
    printf("Initial state:\n");
    printf("A: ");
    for (int i = n; i > 0; i--) {
        printf("%c ", source + i);
    }
    printf("\n");
    printf("B: ");
    for (int i = n; i > 0; i--) {
        printf("_ ");
    }
    printf("\n");
    printf("C: ");
    for (int i = n; i > 0; i--) {
        printf("_ ");
    }
    printf("\n\n");

    // Move the disks from source to destination rod
    move(n, source, destination, temp);

    // Print the final state of the towers
    printf("Final state:\n");
    printf("A: ");
    for (int i = n; i > 0; i--) {
        printf("_ ");
    }
    printf("\n");
    printf("B: ");
    for (int i = n; i > 0; i--) {
        printf("%c ", destination + i);
    }
    printf("\n");
    printf("C: ");
    for (int i = n; i > 0; i--) {
        printf("_ ");
    }
    printf("\n\n");

    return 0;
}

void move(int n, char source, char destination, char temp) {
    if (n == 1) {
        printf("%c -> %c\n", source, destination);
    } else {
        move(n - 1, source, temp, destination);
        move(1, source, destination, temp);
        move(n - 1, temp, destination, source);
    }
}