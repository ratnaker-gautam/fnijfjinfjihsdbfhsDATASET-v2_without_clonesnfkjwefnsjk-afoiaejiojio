//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char* name;
    int value;
} Color;

Color colors[MAX_COLORS];

int getColorValue(char* colorName) {
    int i = 0;
    while (i < MAX_COLORS) {
        if (strcmp(colors[i].name, colorName) == 0) {
            return colors[i].value;
        }
        i++;
    }
    return -1;
}

void initColors() {
    int i = 0;
    colors[i].name = "black";
    colors[i].value = 0x000000;
    i++;

    colors[i].name = "white";
    colors[i].value = 0xFFFFFF;
    i++;

    colors[i].name = "red";
    colors[i].value = 0xFF0000;
    i++;

    colors[i].name = "green";
    colors[i].value = 0x00FF00;
    i++;

    colors[i].name = "blue";
    colors[i].value = 0x0000FF;
    i++;
}

int main() {
    initColors();

    char* input = "Hello, world!";
    int inputLength = strlen(input);

    int colorIndex = 0;
    char* colorName = "red";
    int colorValue = getColorValue(colorName);

    for (int i = 0; i < inputLength; i++) {
        printf("%c", colorValue);
        printf("%c", input[i]);
    }

    return 0;
}