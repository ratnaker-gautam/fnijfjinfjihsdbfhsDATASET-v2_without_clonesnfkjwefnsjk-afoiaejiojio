//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

typedef struct {
    char *name;
    int value;
} Color;

Color colors[] = {
    {"black", 0},
    {"white", 1},
    {"red", 2},
    {"green", 3},
    {"blue", 4},
    {"yellow", 5},
    {"purple", 6},
    {"orange", 7},
    {"gray", 8},
    {"pink", 9},
    {"cyan", 10},
    {"brown", 11},
    {"magenta", 12},
    {"navy", 13},
    {"teal", 14},
    {"lime", 15}
};

int numColors = sizeof(colors) / sizeof(Color);

void printColors() {
    printf("Available colors:\n");
    for (int i = 0; i < numColors; i++) {
        printf("%s (%d)\n", colors[i].name, colors[i].value);
    }
}

int getColorValue(char *colorName) {
    for (int i = 0; i < numColors; i++) {
        if (strcmp(colorName, colors[i].name) == 0) {
            return colors[i].value;
        }
    }
    printf("Invalid color: %s\n", colorName);
    return -1;
}

int main() {
    char input[MAX_LENGTH];
    while (1) {
        printf("Enter a color (or type 'exit' to quit):\n");
        fgets(input, MAX_LENGTH, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        int colorValue = getColorValue(input);
        if (colorValue!= -1) {
            printf("Color value: %d\n", colorValue);
        }
    }
    return 0;
}