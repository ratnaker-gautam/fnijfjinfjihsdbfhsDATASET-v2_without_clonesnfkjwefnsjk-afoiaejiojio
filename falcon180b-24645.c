//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODES 256

typedef struct {
    char name[20];
    int value;
} ColorCode;

ColorCode color_codes[MAX_COLOR_CODES];

int main() {
    int i, num_color_codes = 0;
    char input[100];
    ColorCode *color;

    printf("Enter color codes (in the format '#RRGGBB'):\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (num_color_codes >= MAX_COLOR_CODES) {
            printf("Error: Maximum number of color codes reached.\n");
            exit(1);
        }
        strtok(input, "\n");
        if (sscanf(input, "#%02X%02X%02X", &color->value, &color->value+1, &color->value+2)!= 3) {
            printf("Error: Invalid color code format.\n");
            exit(1);
        }
        strncpy(color->name, input, sizeof(color->name)-1);
        color->name[sizeof(color->name)-1] = '\0';
        num_color_codes++;
        color++;
    }

    printf("Enter a color code to convert:\n");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error: Input error.\n");
        exit(1);
    }
    strtok(input, "\n");

    color = color_codes;
    while (color->name[0]!= '\0') {
        if (strcmp(input, color->name) == 0) {
            printf("RGB value: %02X%02X%02X\n", (color->value >> 16) & 0xFF, (color->value >> 8) & 0xFF, color->value & 0xFF);
            break;
        }
        color++;
    }

    return 0;
}