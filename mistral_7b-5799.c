//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define GRID_SIZE 26

typedef struct {
    char symbol;
    int x, y;
} Grid;

Grid grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            grid[i][j].symbol = i + 'A';
            grid[i][j].x = i;
            grid[i][j].y = j;
        }
    }
}

void encode_text(char text[], int len) {
    for (int i = 0; i < len; ++i) {
        char c = toupper(text[i]);
        int x = (c - 'A') / 3, y = (c - 'A') % 3;
        text[i] = grid[x][y].symbol;
    }
}

void print_ascii_art(char text[]) {
    printf("\033[2J"); // clear screen
    for (int i = 0; text[i] != '\0'; ++i) {
        printf("\033[%d;%dH%c", grid[text[i] / 3][text[i] % 3].y + 5, grid[text[i] / 3][text[i] % 3].x + 65, text[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    init_grid();

    char text[strlen(argv[1]) + 1];
    strcpy(text, argv[1]);

    encode_text(text, strlen(text));
    print_ascii_art(text);

    return 0;
}