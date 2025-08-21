//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE_LENGTH 7
#define HEX_DIGITS "0123456789ABCDEF"
#define MAX_NUM_COLORS 256

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[MAX_NUM_COLORS];
int numColors = 0;

void addColor(char* name, int value) {
    if (numColors >= MAX_NUM_COLORS) {
        printf("Error: Maximum number of colors reached\n");
        return;
    }

    strcpy(colors[numColors].name, name);
    colors[numColors].value = value;
    numColors++;
}

int main() {
    addColor("red", 0xFF0000);
    addColor("green", 0x00FF00);
    addColor("blue", 0x0000FF);
    addColor("yellow", 0xFFFF00);
    addColor("cyan", 0x00FFFF);
    addColor("magenta", 0xFF00FF);
    addColor("black", 0x000000);
    addColor("white", 0xFFFFFF);

    char colorCode[MAX_COLOR_CODE_LENGTH];
    while (1) {
        printf("Enter a color code (or type 'list' to see all colors): ");
        scanf("%s", colorCode);

        if (strcmp(colorCode, "list") == 0) {
            printf("Available colors:\n");
            for (int i = 0; i < numColors; i++) {
                printf("%s: %s\n", colors[i].name, colors[i].name);
            }
        } else {
            int value = 0;
            if (strlen(colorCode) == 6 && colorCode[0] == '#') {
                // hexadecimal color code
                for (int i = 1; i <= 6; i++) {
                    char c = colorCode[i];
                    if (c >= '0' && c <= '9') {
                        value = (value << 4) | (c - '0');
                    } else if (c >= 'A' && c <= 'F') {
                        value = (value << 4) | (c - 'A' + 10);
                    } else if (c >= 'a' && c <= 'f') {
                        value = (value << 4) | (c - 'a' + 10);
                    } else {
                        printf("Error: Invalid color code\n");
                        return 1;
                    }
                }
            } else if (strlen(colorCode) == 3 && colorCode[0] == 'R' && colorCode[1] == 'G' && colorCode[2] == 'B') {
                // RGB color code
                value = (colorCode[3] << 16) | (colorCode[4] << 8) | colorCode[5];
            } else {
                for (int i = 0; i < numColors; i++) {
                    if (strcmp(colorCode, colors[i].name) == 0) {
                        value = colors[i].value;
                        break;
                    }
                }
                if (value == 0) {
                    printf("Error: Unknown color\n");
                    return 1;
                }
            }

            printf("Color code for %s: #%06X\n", colorCode, value);
        }
    }

    return 0;
}