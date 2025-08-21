//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7
#define MAX_COLOR_NAMES 256

typedef struct {
    char *name;
    char code[MAX_CODE_LENGTH];
} Color;

Color colors[MAX_COLOR_NAMES];
int numColors = 0;

void addColor(char *name, char *code) {
    if (numColors >= MAX_COLOR_NAMES) {
        printf("Error: Too many colors defined.\n");
        exit(1);
    }

    strcpy(colors[numColors].name, name);
    strcpy(colors[numColors].code, code);

    numColors++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name>\n", argv[0]);
        return 1;
    }

    char *colorName = argv[1];
    Color *color = NULL;

    for (int i = 0; i < numColors; i++) {
        if (strcmp(colors[i].name, colorName) == 0) {
            color = &colors[i];
            break;
        }
    }

    if (color == NULL) {
        printf("Error: Color '%s' not found.\n", colorName);
        return 1;
    }

    printf("Color code for '%s': %s\n", colorName, color->code);

    return 0;
}