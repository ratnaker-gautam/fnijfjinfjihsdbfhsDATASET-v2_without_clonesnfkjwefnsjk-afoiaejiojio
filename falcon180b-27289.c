//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLOR_NAMES 256
#define MAX_COLOR_CODE_LENGTH 7
#define INVALID_COLOR_CODE 0xFFFFFFFF

typedef struct {
    char name[MAX_COLOR_CODE_LENGTH + 1];
    int code;
} Color;

Color colorTable[MAX_COLOR_NAMES];
int numColors = 0;

void addColor(char* name, int code) {
    strcpy(colorTable[numColors].name, name);
    colorTable[numColors].code = code;
    numColors++;
}

int getColorCode(char* name) {
    for(int i = 0; i < numColors; i++) {
        if(strcmp(colorTable[i].name, name) == 0) {
            return colorTable[i].code;
        }
    }
    return INVALID_COLOR_CODE;
}

int main() {
    addColor("red", 0x00FF0000);
    addColor("green", 0x0000FF00);
    addColor("blue", 0x000000FF);
    addColor("yellow", 0x00FFFF00);
    addColor("cyan", 0x0000FFFF);
    addColor("magenta", 0x00FF00FF);
    addColor("black", 0x00000000);
    addColor("white", 0x00FFFFFF);

    char input[MAX_COLOR_CODE_LENGTH + 1];
    while(1) {
        printf("Enter a color name or code (press enter to exit): ");
        fgets(input, MAX_COLOR_CODE_LENGTH + 1, stdin);
        if(strcmp(input, "\n") == 0) {
            break;
        }
        int code = getColorCode(input);
        if(code == INVALID_COLOR_CODE) {
            printf("Invalid color name.\n");
        } else {
            printf("Color code for '%s': %06X\n", input, code);
        }
    }

    return 0;
}