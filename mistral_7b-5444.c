//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 11

char pattern[HEIGHT][WIDTH];

void setupPattern() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pattern[i][j] = ' ';
        }
        pattern[i][WIDTH / 2] = '*';
    }

    for (i = 0; i < HEIGHT / 2; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (j == WIDTH / 2) continue;
            pattern[i][j] = '*';
            pattern[HEIGHT - i - 1][j] = '*';
        }
    }
}

void printPattern() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", pattern[i][j]);
        }
        printf("\n");
    }
}

int main() {
    setupPattern();
    int i;
    for (i = 0; i < 5; i++) {
        printPattern();
        sleep(1);
        system("clear");
    }

    return 0;
}