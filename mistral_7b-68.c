//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define ART_WIDTH 50
#define ART_HEIGHT 10

typedef struct {
    char symbol;
    int r;
    int g;
    int b;
} pixel;

pixel art[ART_HEIGHT][ART_WIDTH];

void set_pixel(int x, int y, char symbol, int r, int g, int b) {
    art[y][x].symbol = symbol;
    art[y][x].r = r;
    art[y][x].g = g;
    art[y][x].b = b;
}

void print_art() {
    for (int y = 0; y < ART_HEIGHT; y++) {
        for (int x = 0; x < ART_WIDTH; x++) {
            printf("\033[%d;%d;%dm%c\033[0m", y + 1, x + 1, 31 + art[y][x].r, art[y][x].symbol);
        }
        printf("\n");
    }
}

int main() {
    int fd;

    // Initialize the art canvas
    for (int y = 0; y < ART_HEIGHT; y++) {
        for (int x = 0; x < ART_WIDTH; x++) {
            set_pixel(x, y, '.', 30, 30, 30);
        }
    }

    // Draw a star
    set_pixel(25, 5, '*', 35, 0, 30);
    set_pixel(24, 5, '*', 35, 0, 30);
    set_pixel(23, 5, '*', 35, 0, 30);
    set_pixel(22, 5, '*', 35, 0, 30);
    set_pixel(21, 5, '*', 35, 0, 30);
    set_pixel(26, 5, '*', 35, 0, 30);
    set_pixel(27, 5, '*', 35, 0, 30);
    set_pixel(28, 5, '*', 35, 0, 30);
    set_pixel(29, 5, '*', 35, 0, 30);

    // Draw a rainbow line
    for (int x = 0; x < ART_WIDTH; x++) {
        int y = 5;
        int color_index = (x * ART_HEIGHT / ART_WIDTH) * 6;
        set_pixel(x, y, '.', 30 + (color_index % 6) * 5, 30 + ((color_index / 6) % 6) * 5, 30 + ((color_index / 6) / 6) * 5);
        y++;
    }

    // Save the art to a file
    fd = open("art.txt", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }
    print_art();
    fclose(fd);

    // Print the art to the terminal
    print_art();

    return 0;
}