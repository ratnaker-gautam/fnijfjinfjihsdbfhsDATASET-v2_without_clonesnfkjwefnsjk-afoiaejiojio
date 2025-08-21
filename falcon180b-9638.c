//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int value;
} color_t;

// Define the color codes
color_t color_codes[] = {
    {"Black", 0},
    {"White", 7},
    {"Red", 31},
    {"Green", 32},
    {"Yellow", 33},
    {"Blue", 34},
    {"Magenta", 35},
    {"Cyan", 36},
    {"Gray", 37}
};

int main() {
    int num_colors = sizeof(color_codes) / sizeof(color_t);
    char input[100];
    int i, j;

    // Print the list of color codes
    printf("Color Codes:\n");
    for (i = 0; i < num_colors; i++) {
        printf("%-15s %d\n", color_codes[i].name, color_codes[i].value);
    }

    // Get user input
    printf("\nEnter a color code (e.g. 'Red'): ");
    fgets(input, sizeof(input), stdin);

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = toupper(input[i]);
    }

    // Find the corresponding color code
    for (i = 0; i < num_colors; i++) {
        if (strcmp(input, color_codes[i].name) == 0) {
            printf("\nThe color code for %s is %d\n", input, color_codes[i].value);
            break;
        }
    }

    // If color code is not found, print an error message
    if (i == num_colors) {
        printf("\nError: Invalid color code\n");
    }

    return 0;
}