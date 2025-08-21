//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_CODE_LENGTH 7

enum {
    COLOR_BLACK = 0,
    COLOR_RED,
    COLOR_GREEN,
    COLOR_YELLOW,
    COLOR_BLUE,
    COLOR_MAGENTA,
    COLOR_CYAN,
    COLOR_WHITE
};

char *color_names[] = {
    "BLACK",
    "RED",
    "GREEN",
    "YELLOW",
    "BLUE",
    "MAGENTA",
    "CYAN",
    "WHITE"
};

int main() {
    char line[MAX_LINE_LENGTH];
    char *code;
    int color_code;

    printf("Enter a color code: ");
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
        printf("Error: Input too long.\n");
        return 1;
    }

    code = strtok(line, " \t\r\n");
    if (code == NULL || strlen(code)!= 3) {
        printf("Error: Invalid color code.\n");
        return 1;
    }

    color_code = 0;
    if (code[0] == '#') {
        color_code = hex_to_dec(code + 1);
    } else {
        for (int i = 0; i < sizeof(color_names) / sizeof(color_names[0]); i++) {
            if (strcmp(code, color_names[i]) == 0) {
                color_code = i;
                break;
            }
        }
    }

    if (color_code == -1) {
        printf("Error: Invalid color code.\n");
        return 1;
    }

    printf("Color code entered: %s\n", code);
    printf("Color code in decimal: %d\n", color_code);
    printf("Color code in hexadecimal: #%06X\n", color_code);

    return 0;
}

int hex_to_dec(char *hex) {
    int dec = 0;
    int i = 0;

    while (isxdigit(hex[i])) {
        if (isdigit(hex[i])) {
            dec = dec * 16 + hex[i] - '0';
        } else {
            dec = dec * 16 + tolower(hex[i]) - 'a' + 10;
        }
        i++;
    }

    if (i == 0) {
        return -1;
    }

    return dec;
}