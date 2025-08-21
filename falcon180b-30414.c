//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 16

typedef struct {
    char name[10];
    int value;
} Color;

Color colors[MAX_COLORS] = {
    {"black", 0},
    {"white", 7},
    {"red", 1},
    {"green", 2},
    {"yellow", 3},
    {"blue", 4},
    {"magenta", 5},
    {"cyan", 6},
    {"gray", 8},
    {"darkgray", 8},
    {"lightred", 9},
    {"lightgreen", 10},
    {"yellow", 11},
    {"lightblue", 12},
    {"lightmagenta", 13},
    {"lightcyan", 14}
};

int getColorValue(char* colorName) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        if (strcmp(colors[i].name, colorName) == 0) {
            return colors[i].value;
        }
    }
    return -1;
}

int main() {
    char input[100];
    int colorValue;

    while (1) {
        printf("Enter a color name (or type 'quit' to exit): ");
        fgets(input, 100, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        colorValue = getColorValue(input);
        if (colorValue == -1) {
            printf("Invalid color name.\n");
        } else {
            printf("Color value: %d\n", colorValue);
        }
    }

    return 0;
}