//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 100
#define MAX_COLOR_CODES 100

typedef struct {
    char *name;
    int code;
} Color;

Color colors[MAX_COLOR_NAMES];
int numColors;

void addColor(char *name, int code) {
    if (numColors >= MAX_COLOR_NAMES) {
        printf("Error: Maximum number of colors exceeded.\n");
        exit(1);
    }
    colors[numColors].name = strdup(name);
    colors[numColors].code = code;
    numColors++;
}

int main() {
    addColor("red", 31);
    addColor("green", 32);
    addColor("blue", 34);
    addColor("yellow", 33);
    addColor("magenta", 35);
    addColor("cyan", 36);
    addColor("white", 37);
    addColor("black", 30);
    addColor("darkgray", 90);
    addColor("lightred", 91);
    addColor("lightgreen", 92);
    addColor("lightyellow", 93);
    addColor("lightblue", 94);
    addColor("lightmagenta", 95);
    addColor("lightcyan", 96);
    addColor("lightwhite", 97);

    char input[100];
    while (1) {
        printf("Enter a color name: ");
        scanf("%s", input);
        int i;
        for (i = 0; i < numColors; i++) {
            if (strcmp(input, colors[i].name) == 0) {
                printf("%s = %d\n", input, colors[i].code);
                break;
            }
        }
        if (i == numColors) {
            printf("Color not found.\n");
        }
    }

    return 0;
}