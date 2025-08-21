//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>
#include <float.h>
#include <errno.h>
#include <assert.h>
#include <complex.h>
#include <stdbool.h>
#include <tgmath.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *name;
    int value;
} Color;

Color colors[] = {
    {"black", 0},
    {"white", 1},
    {"red", 2},
    {"green", 3},
    {"blue", 4},
    {"yellow", 5},
    {"magenta", 6},
    {"cyan", 7},
    {"gray", 8},
    {"light_red", 9},
    {"light_green", 10},
    {"light_blue", 11},
    {"light_yellow", 12},
    {"light_magenta", 13},
    {"light_cyan", 14},
    {"light_gray", 15}
};

int main() {
    char line[MAX_LINE_LENGTH];
    char *color_name = NULL;
    int color_value = 0;

    printf("Enter a color name: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input
    line[strcspn(line, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; i < strlen(line); i++) {
        line[i] = toupper(line[i]);
    }

    // Search for color in array
    for (int i = 0; i < sizeof(colors) / sizeof(Color); i++) {
        if (strcmp(line, colors[i].name) == 0) {
            color_name = colors[i].name;
            color_value = colors[i].value;
            break;
        }
    }

    if (color_name!= NULL) {
        printf("The color %s has a value of %d.\n", color_name, color_value);
    } else {
        printf("Invalid color name entered.\n");
    }

    return 0;
}