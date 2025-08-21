//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

typedef struct {
    char name[20];
    int rgb[3];
} Color;

Color colors[] = {
    {"RomeoRed", {255, 0, 0}},
    {"JulietRose", {255, 160, 122}},
    {"VeronaViolet", {238, 130, 231}},
    {"MontagueBlue", {50, 153, 213}},
    {"CapuletGreen", {0, 128, 0}}
};

int findColorIndex(char *name) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(name, colors[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

void rgbToHex(int r, int g, int b, char hex[7]) {
    char hexDigits[17] = {"0123456789ABCDEF"};

    hex[0] = hexDigits[(r >> 4) & 0xF];
    hex[1] = hexDigits[r & 0xF];
    hex[2] = hexDigits[(g >> 4) & 0xF];
    hex[3] = hexDigits[g & 0xF];
    hex[4] = hexDigits[(b >> 4) & 0xF];
    hex[5] = hexDigits[b & 0xF];
    hex[6] = '\0';
}

void printColorHex(Color color) {
    char hex[7];

    rgbToHex(color.rgb[0], color.rgb[1], color.rgb[2], hex);

    printf("%s: #%s\n", color.name, hex);
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter the name of a color: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    int index = findColorIndex(input);

    if (index == -1) {
        printf("Sorry, that color name is not recognized.\n");
    } else {
        printColorHex(colors[index]);
    }

    return 0;
}