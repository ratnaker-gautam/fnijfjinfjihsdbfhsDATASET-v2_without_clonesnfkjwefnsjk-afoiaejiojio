//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define CHARACTER_SET ".,-*+=!@#$%^&:;0123456789ABCDEF"

typedef struct {
    int x;
    int y;
    char c;
    int color;
} Cell;

void draw_cell(Cell cell) {
    printf("\x1B[38;5;%dm%c", cell.color, cell.c);
}

void draw_row(Cell *row, int count) {
    for (int i = 0; i < count; i++) {
        draw_cell(row[i]);
    }
    printf("\n");
}

void draw_ascii_art(Cell *ascii_art, int width, int height) {
    for (int y = 0; y < height; y++) {
        draw_row(ascii_art + y * width, width);
    }
}

int main() {
    char *input_file = "input.txt";
    char *output_file = "output.txt";
    FILE *input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }
    FILE *output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Error: could not open output file.\n");
        fclose(input);
        return 1;
    }
    Cell ascii_art[HEIGHT][WIDTH];
    int x = 0;
    int y = 0;
    int color = 0;
    char c;
    while ((c = fgetc(input))!= EOF) {
        if (c == '\n') {
            x = 0;
            y++;
            if (y == HEIGHT) {
                y = 0;
                color++;
                if (color == strlen(CHARACTER_SET)) {
                    color = 0;
                }
            }
        } else if (isprint(c)) {
            Cell *cell = &ascii_art[y][x];
            cell->c = c;
            cell->color = color;
            x++;
        }
    }
    fclose(input);
    fclose(output);
    draw_ascii_art(ascii_art, WIDTH, HEIGHT);
    return 0;
}