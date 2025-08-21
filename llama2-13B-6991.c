//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PRINT_WIDTH 80
#define PRINT_HEIGHT 25

void print_pattern(char *pattern) {
    int i, j;
    for (i = 0; i < PRINT_HEIGHT; i++) {
        for (j = 0; j < PRINT_WIDTH; j++) {
            if (i * PRINT_WIDTH + j % 2 == 0) {
                printf("%c", pattern[i * PRINT_WIDTH + j]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    char pattern[PRINT_HEIGHT][PRINT_WIDTH];
    int i, j;

    // Set the pattern
    for (i = 0; i < PRINT_HEIGHT; i++) {
        for (j = 0; j < PRINT_WIDTH; j++) {
            switch (i * PRINT_WIDTH + j) {
                case 0:
                    pattern[i][j] = 'O';
                    break;
                case 1:
                    pattern[i][j] = ' ';
                    break;
                case 2:
                    pattern[i][j] = 'I';
                    break;
                case 3:
                    pattern[i][j] = 'V';
                    break;
                case 4:
                    pattern[i][j] = 'E';
                    break;
                case 5:
                    pattern[i][j] = 'L';
                    break;
                case 6:
                    pattern[i][j] = 'Y';
                    break;
                case 7:
                    pattern[i][j] = '!';
                    break;
                default:
                    pattern[i][j] = '*';
                    break;
            }
        }
    }

    // Print the pattern
    print_pattern(pattern[0]);

    return 0;
}