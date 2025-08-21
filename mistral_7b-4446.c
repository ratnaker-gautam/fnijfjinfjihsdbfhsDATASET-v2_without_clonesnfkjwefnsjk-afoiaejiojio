//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_COLOR_CODE_LENGTH 7

typedef struct {
    char name[20];
    unsigned int rgb;
} ColorCode;

ColorCode hexToRgb(char *hexColorCode) {
    ColorCode colorCode;
    unsigned int r, g, b, hex;

    hex = strtoul(hexColorCode, NULL, 16);

    r = (hex >> 16) & 0xFF;
    g = (hex >> 8) & 0xFF;
    b = hex & 0xFF;

    colorCode.rgb = (r << 16) | (g << 8) | b;
    strcpy(colorCode.name, hexColorCode);

    return colorCode;
}

void printColorCode(ColorCode colorCode) {
    printf("%s: R=%d, G=%d, B=%d\n", colorCode.name, (int) (colorCode.rgb >> 16), (int) (colorCode.rgb >> 8), (int) (colorCode.rgb & 0xFF));
}

int main() {
    ColorCode colors[] = {
        {"#FF0000", 0xFF0000},
        {"#00FF00", 0x00FF00},
        {"#0000FF", 0x0000FF},
        {"#FFFF00", 0xFFFF00},
        {"#00FFFF", 0x00FFFF},
        {"#FF00FF", 0xFF00FF},
        {"#FFFFFF", 0xFFFFFF},
        {"#800080", 0x800080},
        {"#008000", 0x008000},
        {"#000080", 0x000080}
    };

    int i;

    for (i = 0; i < 10; i++) {
        ColorCode colorCode = hexToRgb(colors[i].name);
        printColorCode(colorCode);
    }

    return 0;
}