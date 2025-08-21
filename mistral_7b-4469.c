//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 51
#define HEIGHT 51
#define MAX_COLOR 256
#define ASCII_ART_SIZE (WIDTH * HEIGHT + WIDTH + 1)

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;

void rgb2ascii(char ascii[ASCII_ART_SIZE], Pixel pixel) {
    const char colors[MAX_COLOR][3] = {
        {'.', '.', '.'}, {':', ':', ':'}, {'#', '#', '#'},
        {'%', '%', '%'}, {'@', '@', '@'}, {'&', '&', '&'},
        {'*', '*', '*'}, {'+', '+', '+'}, {'-', '-', '-'},
        {'|', '|', '|'}, {'_', '_', '_'}, {'=', '=', '='},
        {'>', '>', '>'}, {'<', '<', '<'}, {'!', '!', '!'},
        {'(', '(', '('}, {')', ')', ')'}, {'[', '[', '['},
        {']', ']', ']'}, {'{', '{', '{'},
        {'}', '}', '}'}, {';', ';', ';'}, {'"', '"', '"'},
        {'/', '/', '/'}, {'\\', '\\', '\\'}
    };

    double r_diff = pixel.r - 16.0;
    double g_diff = pixel.g - 8.0;
    double b_diff = pixel.b - 4.0;

    int index_r = (int)floor(r_diff / 3.0) % 16;
    int index_g = (int)floor(g_diff / 2.0) % 8;
    int index_b = (int)floor(b_diff / 1.0) % 8;

    ascii[(int)pixel.r * WIDTH + (int)pixel.g] = colors[index_r][0];
    ascii[(int)pixel.r * WIDTH + (int)pixel.g + 1] = colors[index_r][1];

    ascii[(int)pixel.r * WIDTH + (int)pixel.g + WIDTH] = colors[index_g][0];
    ascii[(int)pixel.r * WIDTH + (int)pixel.g + WIDTH + 1] = colors[index_g][1];
}

int main(void) {
    Pixel image[WIDTH][HEIGHT];
    char ascii_art[ASCII_ART_SIZE];

    // Initialize image with random colors
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i / WIDTH][i % WIDTH] = (Pixel) {rand() % 256, rand() % 256, rand() % 256};
    }

    // Convert image to ASCII art
    memset(ascii_art, 0, ASCII_ART_SIZE * sizeof(char));
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        rgb2ascii(ascii_art + i * WIDTH, image[i / WIDTH][i % WIDTH]);
    }

    // Print ASCII art to console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", ascii_art[y * WIDTH + x]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}