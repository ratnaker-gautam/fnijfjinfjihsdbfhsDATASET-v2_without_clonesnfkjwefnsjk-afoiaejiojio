//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COLORS 1000

typedef struct {
    char name[30];
    int red;
    int green;
    int blue;
} Color;

Color colors[MAX_COLORS];
int numColors = 0;

void addColor(char* name, int red, int green, int blue) {
    strcpy(colors[numColors].name, name);
    colors[numColors].red = red;
    colors[numColors].green = green;
    colors[numColors].blue = blue;
    numColors++;
}

int main() {
    addColor("red", 255, 0, 0);
    addColor("blue", 0, 0, 255);
    addColor("green", 0, 255, 0);
    addColor("yellow", 255, 255, 0);
    addColor("cyan", 0, 255, 255);
    addColor("magenta", 255, 0, 255);
    addColor("white", 255, 255, 255);
    addColor("black", 0, 0, 0);

    char input[50];
    while (1) {
        printf("Enter a color name or type 'exit' to quit: ");
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            break;
        }

        int found = 0;
        for (int i = 0; i < numColors; i++) {
            if (strcmp(colors[i].name, input) == 0) {
                printf("%s: %d, %d, %d\n", input, colors[i].red, colors[i].green, colors[i].blue);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Color not found.\n");
        }
    }

    return 0;
}