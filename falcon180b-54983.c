//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7

typedef struct {
    char *code;
    int value;
} ColorCode;

ColorCode color_codes[] = {
    {"black", 0},
    {"maroon", 1},
    {"green", 2},
    {"olive", 3},
    {"navy", 4},
    {"purple", 5},
    {"teal", 6},
    {"silver", 7},
    {"gray", 8},
    {"red", 9},
    {"lime", 10},
    {"yellow", 11},
    {"blue", 12},
    {"fuchsia", 13},
    {"aqua", 14},
    {"white", 15}
};

int main() {
    int num_codes = sizeof(color_codes) / sizeof(ColorCode);
    char input[MAX_CODE_LENGTH + 1];

    printf("Enter a color code (up to %d characters): ", MAX_CODE_LENGTH);
    fgets(input, MAX_CODE_LENGTH + 1, stdin);

    input[strcspn(input, "\n")] = '\0'; // remove newline character

    int code_value = -1;
    for (int i = 0; i < num_codes; i++) {
        if (strcmp(input, color_codes[i].code) == 0) {
            code_value = color_codes[i].value;
            break;
        }
    }

    if (code_value == -1) {
        printf("Invalid color code.\n");
    } else {
        printf("Color code value: %d\n", code_value);
    }

    return 0;
}