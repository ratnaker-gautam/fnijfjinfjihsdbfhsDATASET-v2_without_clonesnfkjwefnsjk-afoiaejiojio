//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define CHAR_ARRAY_SIZE 100

void print_pattern(char *pattern) {
    int i, j, k;
    char c;

    for (i = 0; i < strlen(pattern); i++) {
        c = pattern[i];
        if (c == 'A') {
            for (j = 0; j < 5; j++) {
                printf("%c", c);
            }
        } else if (c == 'B') {
            for (j = 0; j < 3; j++) {
                printf("%c", c);
            }
            for (k = 0; k < 2; k++) {
                printf("*");
            }
        } else if (c == 'C') {
            for (j = 0; j < 2; j++) {
                printf("%c", c);
            }
            for (k = 0; k < 3; k++) {
                printf("*");
            }
        } else {
            for (j = 0; j < 1; j++) {
                printf("%c", c);
            }
        }
    }
}

int main() {
    char pattern[CHAR_ARRAY_SIZE];
    srand(time(NULL));

    for (int i = 0; i < CHAR_ARRAY_SIZE; i++) {
        pattern[i] = 'A' + (rand() % 2);
    }

    print_pattern(pattern);

    return 0;
}