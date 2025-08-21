//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
// Color Code Converter
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color codes
#define RED 1
#define GREEN 2
#define BLUE 3

// Define the color names
const char *color_names[] = {
    "Red",
    "Green",
    "Blue"
};

// Define the color codes
const char *color_codes[] = {
    "1",
    "2",
    "3"
};

// Function to convert a color code to a color name
void convert_color_code_to_name(int color_code) {
    // Check if the color code is valid
    if (color_code >= RED && color_code <= BLUE) {
        printf("%s\n", color_names[color_code - 1]);
    } else {
        printf("Invalid color code.\n");
    }
}

// Function to convert a color name to a color code
void convert_color_name_to_code(const char *color_name) {
    // Check if the color name is valid
    for (int i = 0; i < sizeof(color_names) / sizeof(color_names[0]); i++) {
        if (strcmp(color_name, color_names[i]) == 0) {
            printf("%s\n", color_codes[i]);
            break;
        }
    }
}

int main() {
    // Get the user's input
    printf("Enter a color code or color name: ");
    char input[20];
    fgets(input, 20, stdin);

    // Check if the input is a color code or name
    int color_code = atoi(input);
    if (color_code > 0) {
        convert_color_code_to_name(color_code);
    } else {
        convert_color_name_to_code(input);
    }

    return 0;
}