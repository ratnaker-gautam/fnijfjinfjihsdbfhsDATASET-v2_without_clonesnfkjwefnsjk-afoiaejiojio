//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1000

typedef struct {
    char *name;
    int value;
} Color;

Color colors[] = {
    {"black", 0},
    {"white", 7},
    {"red", 31},
    {"green", 32},
    {"yellow", 33},
    {"blue", 34},
    {"magenta", 35},
    {"cyan", 36},
    {"gray", 37}
};

int getColorIndex(char *colorName) {
    int i;
    for (i = 0; i < sizeof(colors) / sizeof(Color); i++) {
        if (strcmp(colorName, colors[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char input[MAX_SIZE];
    Color color;
    int i;

    printf("Enter a color name: ");
    fgets(input, MAX_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0';

    i = getColorIndex(input);

    if (i == -1) {
        printf("Invalid color name.\n");
    } else {
        color = colors[i];
        printf("Color code for %s: %d\n", color.name, color.value);
    }

    return 0;
}