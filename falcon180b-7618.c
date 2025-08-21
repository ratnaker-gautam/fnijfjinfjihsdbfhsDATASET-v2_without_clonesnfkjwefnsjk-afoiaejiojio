//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7

typedef struct color_code {
    char code[MAX_CODE_LENGTH];
    int value;
} ColorCode;

ColorCode color_codes[] = {
    {"BLACK", 0},
    {"RED", 1},
    {"GREEN", 2},
    {"YELLOW", 3},
    {"BLUE", 4},
    {"MAGENTA", 5},
    {"CYAN", 6},
    {"WHITE", 7},
    {"GRAY", 8},
    {"LIGHT_RED", 9},
    {"LIGHT_GREEN", 10},
    {"LIGHT_YELLOW", 11},
    {"LIGHT_BLUE", 12},
    {"LIGHT_MAGENTA", 13},
    {"LIGHT_CYAN", 14},
    {"LIGHT_WHITE", 15}
};

int num_color_codes = sizeof(color_codes) / sizeof(ColorCode);

int get_color_value(char* color_name) {
    for (int i = 0; i < num_color_codes; i++) {
        if (strcmp(color_name, color_codes[i].code) == 0) {
            return color_codes[i].value;
        }
    }
    return -1;
}

void print_color_codes() {
    printf("Color Codes:\n");
    for (int i = 0; i < num_color_codes; i++) {
        printf("%s (%d)\n", color_codes[i].code, color_codes[i].value);
    }
}

int main() {
    print_color_codes();

    char color_name[MAX_CODE_LENGTH];
    while (1) {
        printf("\nEnter a color name: ");
        scanf("%s", color_name);

        int color_value = get_color_value(color_name);
        if (color_value == -1) {
            printf("Invalid color name.\n");
        } else {
            printf("Color value for '%s': %d\n", color_name, color_value);
            break;
        }
    }

    return 0;
}