//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: cheerful
// Rainbow Your Day with Color Codes!

#include <stdio.h>
#include <stdlib.h>

// Color Code Palette - paint your world with these vibrant hues!
typedef struct {
    char *name;
    unsigned char r, g, b;
} Color;

// Our colorful cast of characters - a rainbow of possibilities!
Color colors[] = {
    {"Candy Apple Red",   255,   0,   0},
    {"Goldenrod",         218, 165,   32},
    {"Emerald Green",       0, 102,   0},
    {"Royal Blue",         0,   0, 255},
    {"Lilac",             204, 153, 255},
    {"Sunshine Yellow",   255, 255,   0},
    {"Midnight Black",       0,   0,   0},
    {"Snow White",         255, 255, 255},
    {NULL, 0, 0, 0} // The end of our rainbow
};

// Let's sprinkle some color magic!
int main() {
    // Declare a canvas of colors
    unsigned char color_codes[9][3];

    // Fill the canvas with vibrant hues
    for (int i = 0; colors[i].name != NULL; i++) {
        color_codes[i][0] = colors[i].r;
        color_codes[i][1] = colors[i].g;
        color_codes[i][2] = colors[i].b;
    }

    // Display the color code masterpiece!
    printf("Behold, the vibrant canvas of color codes:\n\n");
    for (int i = 0; i < 9; i++) {
        printf("%s: #%02X%02X%02X\n",
            colors[i].name,
            color_codes[i][0],
            color_codes[i][1],
            color_codes[i][2]);
    }

    printf("\nMay these colorful codes brighten your day!");

    return 0;
}