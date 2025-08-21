//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RGB_SIZE 3
#define COLOR_COUNT 16

char *colors[] = {
    "black",     "dark red",     "dark green",     "brown",
    "dark blue",  "dark magenta",  "dark cyan",    "dark gray",
    "gray",      "red",         "green",        "yellow",
    "blue",      "magenta",      "cyan",         "white"
};

int rgb_vals[COLOR_COUNT][RGB_SIZE] = {
    {0, 0, 0},
    {128, 0, 0},
    {0, 128, 0},
    {128, 128, 0},
    {0, 0, 128},
    {128, 0, 128},
    {0, 128, 128},
    {192, 192, 192},
    {128, 128, 128},
    {255, 0, 0},
    {0, 255, 0},
    {255, 255, 0},
    {0, 0, 255},
    {255, 0, 255},
    {0, 255, 255},
    {255, 255, 255}
};

int get_color_index(char *color) {
    for (int i = 0; i < COLOR_COUNT; i++) {
        if (strcmp(color, colors[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void print_rgb(int rgb[RGB_SIZE]) {
    printf("RGB values: (%d, %d, %d)\n", rgb[0], rgb[1], rgb[2]);
}

int main() {
    char input[256];
    int color_index;
    int rgb[RGB_SIZE];

    printf("Enter a color name (e.g. 'red', 'white', etc.): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    color_index = get_color_index(input);
    if (color_index == -1) {
        printf("Invalid color name.\n");
        return 1;
    }

    memcpy(rgb, rgb_vals[color_index], sizeof(rgb));

    printf("Color: %s\n", input);
    print_rgb(rgb);

    return 0;
}