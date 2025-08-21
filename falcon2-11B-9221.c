//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: lively
#include <stdio.h>

int main() {
    int i, j;
    char pattern[] = "*";

    // Print the pattern horizontally
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 5; j++) {
            printf("%s", pattern);
        }
        printf("\n");
    }

    // Print the pattern vertically
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            printf("%s", pattern);
        }
        printf("\n");
    }

    // Print the pattern diagonally
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%s", pattern);
        }
        printf("\n");
    }

    // Print the pattern horizontally, mirrored
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 5; j++) {
            printf("%s", pattern);
        }
        printf("\n");
    }

    // Print the pattern vertically, mirrored
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            printf("%s", pattern);
        }
        printf("\n");
    }

    // Print the pattern diagonally, mirrored
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%s", pattern);
        }
        printf("\n");
    }

    return 0;
}