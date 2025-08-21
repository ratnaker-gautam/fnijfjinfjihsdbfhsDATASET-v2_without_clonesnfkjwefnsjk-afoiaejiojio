//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7

typedef struct {
    char *code;
    int value;
} CodeValue;

CodeValue colorCodeTable[] = {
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

int numColorCodes = sizeof(colorCodeTable) / sizeof(CodeValue);

int main() {
    char input[MAX_CODE_LENGTH + 1];
    int i, value;

    printf("Enter a color code (max %d characters): ", MAX_CODE_LENGTH);
    fgets(input, MAX_CODE_LENGTH + 1, stdin);
    input[strcspn(input, "\n")] = '\0';

    value = -1;
    for (i = 0; i < numColorCodes; i++) {
        if (strcmp(input, colorCodeTable[i].code) == 0) {
            value = colorCodeTable[i].value;
            break;
        }
    }

    if (value == -1) {
        printf("Invalid color code.\n");
    } else {
        printf("The color code '%s' has a value of %d.\n", input, value);
    }

    return 0;
}