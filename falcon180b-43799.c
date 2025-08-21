//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000
#define MAX_COLOR_NAMES 100

typedef struct {
    char *name;
    int value;
} ColorName;

ColorName colorNames[MAX_COLOR_NAMES];
int numColorNames = 0;

void addColorName(char *name, int value) {
    if (numColorNames >= MAX_COLOR_NAMES) {
        printf("Error: Too many color names defined.\n");
        exit(1);
    }

    colorNames[numColorNames].name = strdup(name);
    colorNames[numColorNames].value = value;
    numColorNames++;
}

int getColorValue(char *name) {
    int i;

    for (i = 0; i < numColorNames; i++) {
        if (strcmp(colorNames[i].name, name) == 0) {
            return colorNames[i].value;
        }
    }

    printf("Error: Unknown color name '%s'.\n", name);
    exit(1);
}

int main() {
    char line[MAX_LINE_SIZE];
    char *token;
    int value;

    addColorName("red", 0x000000FF);
    addColorName("green", 0x00FF0000);
    addColorName("blue", 0xFF000000);

    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        token = strtok(line, " ");

        while (token!= NULL) {
            if (isdigit(token[0])) {
                value = strtol(token, NULL, 16);
                printf("%.2X ", value);
            } else {
                value = getColorValue(token);
                printf("%d ", value);
            }

            token = strtok(NULL, " ");
        }

        printf("\n");
    }

    return 0;
}