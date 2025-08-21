//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

typedef struct {
    char char_value;
    int foreground_color;
    int background_color;
} Cell;

void print_ascii_art(Cell image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", image[i][j].char_value);
        }
        printf("\n");
    }
}

void load_image(char* filename, Cell image[HEIGHT][WIDTH]) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    int x = 0;
    int y = 0;

    while (fscanf(fp, "%c", &image[y][x].char_value)!= EOF) {
        if (image[y][x].char_value == '\n') {
            y++;
            x = 0;
        } else {
            x++;
        }
    }

    fclose(fp);
}

void convert_to_ascii_art(Cell image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int brightness = (int)image[i][j].char_value;

            if (brightness < 128) {
                image[i][j].foreground_color = 0;  // black
            } else {
                image[i][j].foreground_color = 1;  // white
            }

            image[i][j].background_color = 0;  // black
        }
    }
}

void main() {
    Cell image[HEIGHT][WIDTH];
    load_image("image.txt", image);
    convert_to_ascii_art(image);
    print_ascii_art(image);
}