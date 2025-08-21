//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7
#define NUM_COLORS 16

typedef struct {
    char *name;
    char code[MAX_CODE_LENGTH];
} Color;

Color colors[NUM_COLORS] = {
    {"Black", "\033[30m"},
    {"Red", "\033[31m"},
    {"Green", "\033[32m"},
    {"Yellow", "\033[33m"},
    {"Blue", "\033[34m"},
    {"Magenta", "\033[35m"},
    {"Cyan", "\033[36m"},
    {"White", "\033[37m"},
    {"Bright Black", "\033[30;1m"},
    {"Bright Red", "\033[31;1m"},
    {"Bright Green", "\033[32;1m"},
    {"Bright Yellow", "\033[33;1m"},
    {"Bright Blue", "\033[34;1m"},
    {"Bright Magenta", "\033[35;1m"},
    {"Bright Cyan", "\033[36;1m"},
    {"Bright White", "\033[37;1m"}
};

int main() {
    char input[100];
    int i;

    // Print header
    printf("Color Code Converter\n");
    printf("======================\n");

    // Get user input
    printf("Enter a color name: ");
    fgets(input, 100, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = toupper(input[i]);
    }

    // Find color in list
    Color *color = NULL;
    for (i = 0; i < NUM_COLORS; i++) {
        if (strcmp(colors[i].name, input) == 0) {
            color = &colors[i];
            break;
        }
    }

    // Print result
    if (color == NULL) {
        printf("Invalid color name.\n");
    } else {
        printf("Color code for %s is: %s\n", input, color->code);
    }

    return 0;
}