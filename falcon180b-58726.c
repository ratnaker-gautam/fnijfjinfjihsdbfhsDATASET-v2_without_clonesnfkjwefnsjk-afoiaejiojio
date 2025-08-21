//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 256

typedef struct {
    char *name;
    int value;
} ColorName;

ColorName colorNames[MAX_COLOR_NAMES];
int numColorNames = 0;

void addColorName(char *name, int value) {
    if (numColorNames >= MAX_COLOR_NAMES) {
        printf("Error: Too many color names defined.\n");
        exit(1);
    }

    numColorNames++;
    colorNames[numColorNames - 1].name = strdup(name);
    colorNames[numColorNames - 1].value = value;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name>\n", argv[0]);
        exit(1);
    }

    char *colorName = argv[1];
    int value = 0;

    for (int i = 0; i < numColorNames; i++) {
        if (strcmp(colorNames[i].name, colorName) == 0) {
            value = colorNames[i].value;
            break;
        }
    }

    if (value == 0) {
        printf("Error: Unknown color name '%s'.\n", colorName);
        exit(1);
    }

    printf("Color code for '%s': #%06X\n", colorName, value);

    return 0;
}