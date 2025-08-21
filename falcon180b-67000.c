//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_CODE_LENGTH 7
#define HEX_DIGITS "0123456789ABCDEF"

typedef struct {
    char *name;
    int value;
} ColorCode;

ColorCode color_codes[] = {
    {"black", 0},
    {"white", 7},
    {"red", 1},
    {"green", 2},
    {"blue", 4},
    {"yellow", 6},
    {"magenta", 5},
    {"cyan", 3},
    {"gray", 8}
};

int num_color_codes = sizeof(color_codes) / sizeof(ColorCode);

int get_color_code(char *name) {
    for (int i = 0; i < num_color_codes; i++) {
        if (strcmp(name, color_codes[i].name) == 0) {
            return color_codes[i].value;
        }
    }
    return -1;
}

void print_code_table() {
    printf("Code\tColor\n");
    for (int i = 0; i < num_color_codes; i++) {
        printf("%d\t%s\n", color_codes[i].value, color_codes[i].name);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char code[MAX_CODE_LENGTH];
    int code_value;

    printf("Enter a color code (or type 'table' for a list of codes):\n");
    fgets(line, MAX_LINE_LENGTH, stdin);

    if (strcmp(line, "table") == 0) {
        print_code_table();
        return 0;
    }

    code_value = get_color_code(line);

    if (code_value == -1) {
        printf("Invalid color code.\n");
        return 1;
    }

    sprintf(code, "%s", HEX_DIGITS + (code_value * 3));

    printf("The color code for %s is %s.\n", line, code);

    return 0;
}