//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 40
#define HEIGHT 10

char art[HEIGHT][WIDTH];

void createArtTable() {
    char table[128][3] = {0};

    int i, j;
    for (i = 0; i < 128; ++i) {
        table[i][0] = i;
        if (isalpha(i))
            table[i][1] = i + 32;
        else if (isdigit(i))
            table[i][1] = i + 48 - '0';
        else if (i == ' ')
            table[i][1] = ' ';
        else {
            for (j = 0; j < 3; ++j)
                art[0][j] = i;
            strcpy(table[i], art[0]);
        }
    }

    int x, y;
    for (x = 0; x < WIDTH; ++x) {
        for (y = 0; y < HEIGHT; ++y) {
            art[y][x] = table[rand() % 128][0];
        }
    }
}

void printArt(char text[]) {
    int i, j, k;

    for (i = 0; i < strlen(text); ++i) {
        char c = text[i];
        if (isalpha(c))
            c = text[i] + 32;
        for (j = 0; j < HEIGHT; ++j) {
            for (k = 0; k < WIDTH; ++k) {
                if (art[j][k] == c) {
                    printf("\033[1;%d;%dH%c", j + 1, k + 1, 128 | (i % 2 == 0 ? 31 : 34));
                    break;
                }
            }
        }
    }

    printf("\033[1;%d;%dH", HEIGHT + 1, 1);
}

int main() {
    srand(time(NULL));
    createArtTable();

    char text[100];
    printf("Enter the text: ");
    scanf("%s", text);

    printArt(text);

    return 0;
}