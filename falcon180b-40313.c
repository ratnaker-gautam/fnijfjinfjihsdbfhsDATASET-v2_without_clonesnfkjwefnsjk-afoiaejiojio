//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7
#define NUM_COLORS 16

typedef struct {
    char *name;
    int value;
} Color;

Color colors[NUM_COLORS] = {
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
    char input[MAX_CODE_LENGTH + 1];
    int i, j, len;
    Color *color;

    printf("Enter a color code (3 or 6 characters): ");
    fgets(input, MAX_CODE_LENGTH + 1, stdin);
    len = strlen(input) - 1;

    if (len == 3) {
        for (i = 0; i < NUM_COLORS; i++) {
            if (strcasecmp(colors[i].name, input) == 0) {
                printf("RGB value: %d\n", colors[i].value);
                return 0;
            }
        }
        printf("Invalid color code.\n");
    } else if (len == 6) {
        for (i = 0; i < NUM_COLORS; i++) {
            if (strcasecmp(colors[i].name, input) == 0) {
                printf("RGB value: %d\n", colors[i].value);
                return 0;
            }
        }
        printf("Invalid color code.\n");
    } else {
        printf("Invalid color code length.\n");
    }

    return 0;
}