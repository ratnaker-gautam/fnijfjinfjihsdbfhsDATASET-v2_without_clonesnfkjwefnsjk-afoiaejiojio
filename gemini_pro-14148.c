//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color code structure
typedef struct color_code {
    char *name;
    int red;
    int green;
    int blue;
} color_code;

// Define an array of color codes
color_code colors[] = {
    {"black", 0, 0, 0},
    {"white", 255, 255, 255},
    {"red", 255, 0, 0},
    {"green", 0, 255, 0},
    {"blue", 0, 0, 255},
    {"cyan", 0, 255, 255},
    {"magenta", 255, 0, 255},
    {"yellow", 255, 255, 0}
};

// Define the number of colors in the array
#define NUM_COLORS (sizeof(colors) / sizeof(color_code))

// Function to print the color codes
void print_colors(void) {
    for (int i = 0; i < NUM_COLORS; i++) {
        printf("%s: %d, %d, %d\n", colors[i].name, colors[i].red, colors[i].green, colors[i].blue);
    }
}

// Function to convert a color name to a color code
color_code *get_color_code(char *name) {
    for (int i = 0; i < NUM_COLORS; i++) {
        if (strcmp(name, colors[i].name) == 0) {
            return &colors[i];
        }
    }

    return NULL;
}

// Function to convert a color code to a color name
char *get_color_name(color_code *code) {
    for (int i = 0; i < NUM_COLORS; i++) {
        if (code->red == colors[i].red && code->green == colors[i].green && code->blue == colors[i].blue) {
            return colors[i].name;
        }
    }

    return NULL;
}

// Main function
int main(void) {
    // Print the color codes
    print_colors();

    // Get the color code for the color "red"
    color_code *red = get_color_code("red");

    // Print the color code for the color "red"
    printf("The color code for \"red\" is: %d, %d, %d\n", red->red, red->green, red->blue);

    // Get the color name for the color code (255, 0, 0)
    char *color_name = get_color_name(&colors[2]);

    // Print the color name for the color code (255, 0, 0)
    printf("The color name for the color code (255, 0, 0) is: %s\n", color_name);

    return 0;
}