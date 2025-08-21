//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 10
#define DELAY 100000

char pattern[HEIGHT][WIDTH];

void print_banner() {
    printf("\n");
    printf("**********************************************************\n");
    printf("*                                                        *\n");
    printf("*            A Brave Knight's Pattern Printing Quest      *\n");
    printf("*                                                        *\n");
    printf("**********************************************************\n");
}

void print_pattern() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pattern[i][j] = (i % 2 == 0 && j % 2 == 0) ? '*' : ' ';
            pattern[i][j] = (i % 2 == 0 && j % 2 != 0) ? 'O' : pattern[i][j];
            pattern[i][j] = (i % 2 != 0 && j % 2 == 0) ? '|' : pattern[i][j];
            pattern[i][j] = (i % 2 != 0 && j % 2 != 0) ? ' ' : pattern[i][j];
        }
        pattern[i][WIDTH - 1] = '\0';
        printf("%s\n", pattern[i]);
        usleep(DELAY);
    }
}

int main() {
    int i;
    srand(time(NULL));

    print_banner();

    for (i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pattern[i][j] = rand() % 2 == 0 ? '.' : '#';
        }
        pattern[i][WIDTH - 1] = '\0';
    }

    print_pattern();

    printf("\n Quest Completed! Pattern Printed Bravely!\n");

    return 0;
}