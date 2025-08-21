//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the color codes
typedef struct {
    char *name;
    int r;
    int g;
    int b;
} color_code;

color_code colors[] = {
    {"black",   0,   0,   0},
    {"white", 255, 255, 255},
    {"red",    255,   0,   0},
    {"green",   0, 255,   0},
    {"blue",    0,   0, 255},
    {"yellow", 255, 255,   0},
    {"magenta", 255,   0, 255},
    {"cyan",    0, 255, 255},
    {"gray",   128, 128, 128},
    {"maroon", 128,   0,   0},
    {"olive",  128, 128,   0},
    {"purple", 128,   0, 128},
    {"teal",    0, 128, 128},
    {"navy",    0,   0, 128},
    {"sienna", 160,  82,  45},
    {"chocolate", 210, 105,  30},
    {"gold",   255, 215,   0},
    {"coral",  255, 128,  128},
    {"orchid", 218, 112, 214},
    {"violet", 238, 130, 238}
};

// Convert a color name to a color code
color_code *color_name_to_code(char *name) {
    for (int i = 0; i < sizeof(colors) / sizeof(color_code); i++) {
        if (strcmp(name, colors[i].name) == 0) {
            return &colors[i];
        }
    }

    return NULL;
}

// Convert a color code to a color name
char *color_code_to_name(color_code *code) {
    for (int i = 0; i < sizeof(colors) / sizeof(color_code); i++) {
        if (code->r == colors[i].r && code->g == colors[i].g && code->b == colors[i].b) {
            return colors[i].name;
        }
    }

    return NULL;
}

// Print the color codes for all the colors
void print_color_codes() {
    for (int i = 0; i < sizeof(colors) / sizeof(color_code); i++) {
        printf("%s: %d, %d, %d\n", colors[i].name, colors[i].r, colors[i].g, colors[i].b);
    }
}

// Get the color code from the user
color_code *get_color_code() {
    char name[20];
    printf("Enter the color name: ");
    scanf("%s", name);

    return color_name_to_code(name);
}

// Print the color name for the given color code
void print_color_name(color_code *code) {
    char *name = color_code_to_name(code);
    if (name != NULL) {
        printf("The color name is: %s\n", name);
    } else {
        printf("Invalid color code.\n");
    }
}

// Main function
int main() {
    // Print the color codes for all the colors
    print_color_codes();

    // Get the color code from the user
    color_code *code = get_color_code();

    // Print the color name for the given color code
    print_color_name(code);

    return 0;
}