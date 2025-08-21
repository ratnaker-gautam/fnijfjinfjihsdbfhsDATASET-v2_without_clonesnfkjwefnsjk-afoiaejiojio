//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PRINT_WIDTH 80
#define PRINT_HEIGHT 25

void print_pattern(void);

int main(void)
{
    srand(time(NULL));

    print_pattern();

    return 0;
}

void print_pattern(void)
{
    char name[PRINT_WIDTH];
    int i, j, k;
    char c;

    // Set the pattern
    for (i = 0; i < PRINT_HEIGHT; i++) {
        for (j = 0; j < PRINT_WIDTH; j++) {
            c = ' ';
            if (i % 2 == 0) {
                c = ' ';
            } else {
                c = '*';
            }
            name[j] = c;
        }
        printf("%s\n", name);
    }

    // Add some noise
    for (k = 0; k < 10; k++) {
        i = rand() % PRINT_HEIGHT;
        j = rand() % PRINT_WIDTH;
        name[j] = 'X';
    }

    // Print the pattern
    for (i = 0; i < PRINT_HEIGHT; i++) {
        for (j = 0; j < PRINT_WIDTH; j++) {
            putchar(name[j]);
        }
        putchar('\n');
    }
}