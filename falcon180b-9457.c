//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: Romeo and Juliet
#include <stdio.h>

int main() {
    int i, j, k;

    // Act 1, Scene 1
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Act 2, Scene 1
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if (i == j) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Act 3, Scene 1
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if ((i == j) || (i == 19 - j)) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Act 4, Scene 1
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if ((i == j) || (i == 19 - j)) {
                printf("*");
            } else if ((j == 19 - i) && (i < j)) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Act 5, Scene 1
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if ((i == j) || (i == 19 - j)) {
                printf("*");
            } else if ((j == 19 - i) && (i < j)) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}