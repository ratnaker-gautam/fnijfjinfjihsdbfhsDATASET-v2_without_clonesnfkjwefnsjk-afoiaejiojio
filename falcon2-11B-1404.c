//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: standalone
#include <stdio.h>

int main() {
    // Print stars
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Print squares
    for (int i = 1; i <= 5; i++) {
        for (int j = 0; j < i; j++) {
            printf("#");
        }
        printf("\n");
    }

    // Print diamonds
    for (int i = 1; i <= 5; i++) {
        for (int j = 0; j < i; j++) {
            printf("#");
        }
        printf("\n");
        for (int j = 0; j < i - 1; j++) {
            printf("#");
        }
        printf("\n");
    }

    // Print triangles
    for (int i = 1; i <= 5; i++) {
        for (int j = 0; j < i; j++) {
            printf("#");
        }
        printf("\n");
        for (int j = 0; j < i - 1; j++) {
            printf("#");
        }
        printf("\n");
    }

    // Print Xs
    for (int i = 1; i <= 5; i++) {
        for (int j = 0; j < i; j++) {
            printf("X");
        }
        printf("\n");
    }

    return 0;
}