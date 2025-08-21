//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 25
#define OFFSET 3

void print_hexagon(int row) {
    int i, j;
    char hex[SIZE][SIZE];

    memset(hex, ' ', sizeof(hex));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j <= i; j++) {
            hex[i][j] = (row > i && j < SIZE - i - 1) ? '#' : ' ';
        }
        for (; j < SIZE; j++) {
            hex[i][j] = (i == SIZE / 2 || j == SIZE / 2) ? '#' : ' ';
        }
        for (; j >= 0; j--) {
            hex[i][j] = (row < i && j > SIZE - i - 1) ? '#' : ' ';
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            putchar(hex[i][j] == ' ' ? ' ' : hex[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    int row, col, i, j, k, l;

    srand(time(NULL));

    for (row = 0; row < 6; row++) {
        for (col = OFFSET + row; col < SIZE - OFFSET - row; col++) {
            i = (col - OFFSET - row) / 2;
            j = col;
            k = SIZE - 1 - (i + row);
            l = SIZE - 1 - (j - i);

            if (rand() % 2) {
                print_hexagon(i);
                printf("\033[%d;%dH", k, l);
            }
        }
        usleep(100000);
        system("clear");
    }

    return 0;
}