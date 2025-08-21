//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PATTERN_LENGTH 20
#define MAX_STEPS 10

void print_pattern(char *pattern) {
    int i, j;
    for (i = 0; i < strlen(pattern); i++) {
        switch (pattern[i]) {
            case 'F':
                for (j = 0; j < 3; j++) {
                    printf(" ");
                }
                break;
            case 'L':
                for (j = 0; j < 2; j++) {
                    printf(" ");
                }
                break;
            case 'R':
                for (j = 0; j < 2; j++) {
                    printf(" ");
                }
                break;
            case 'U':
                for (j = 0; j < 3; j++) {
                    printf(" ");
                }
                break;
            default:
                printf("%c", pattern[i]);
                break;
        }
    }
}

int main() {
    char pattern[MAX_PATTERN_LENGTH];
    int steps = 0;

    printf("Enter a pattern (up to %d characters): ", MAX_PATTERN_LENGTH);
    fgets(pattern, MAX_PATTERN_LENGTH, stdin);

    printf("You entered:\n");
    print_pattern(pattern);

    printf("Now, let's dance! (%d steps)\n", MAX_STEPS);

    for (int i = 0; i < MAX_STEPS; i++) {
        steps++;
        switch (i % 4) {
            case 0:
                printf("Left foot forward, right foot backward.\n");
                break;
            case 1:
                printf("Right foot forward, left foot backward.\n");
                break;
            case 2:
                printf("Both feet together, swaying side to side.\n");
                break;
            case 3:
                printf("Left foot backward, right foot forward.\n");
                break;
        }
        print_pattern(pattern);
    }

    printf("We've danced %d steps together!\n", steps);

    return 0;
}