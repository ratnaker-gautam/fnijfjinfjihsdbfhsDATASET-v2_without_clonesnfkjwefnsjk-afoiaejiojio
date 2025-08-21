//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define ARRAY_SIZE 10

void print_pattern(char *pattern, int len) {
    int i, j;
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            if (i == j) {
                printf(" %c", pattern[i]);
            } else {
                printf(" %c%c", pattern[i], pattern[j]);
            }
        }
        printf("\n");
    }
}

int main() {
    char pattern[MAX_STR_LEN];
    int i, j, len;

    // Generate a random pattern
    for (i = 0; i < MAX_STR_LEN; i++) {
        pattern[i] = 'a' + (rand() % 26);
    }

    // Print the pattern in a spiral
    len = strlen(pattern);
    print_pattern(pattern, len);

    // Print the pattern in a zig-zag
    len = strlen(pattern);
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            if (i == j) {
                printf(" %c", pattern[i]);
            } else {
                printf(" %c%c", pattern[i], pattern[j]);
            }
        }
        printf("\n");
    }

    // Print the pattern in a matrix
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            printf("%c", pattern[i * len + j]);
        }
        printf("\n");
    }

    return 0;
}