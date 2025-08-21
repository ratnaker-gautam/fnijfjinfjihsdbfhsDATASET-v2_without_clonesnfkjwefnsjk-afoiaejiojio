//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[MAX_COLORS];
int numColors = 0;

void addColor(char* name, int value) {
    if (numColors >= MAX_COLORS) {
        printf("Error: Too many colors defined.\n");
        exit(1);
    }

    strcpy(colors[numColors].name, name);
    colors[numColors].value = value;
    numColors++;
}

int main() {
    addColor("red", 0xFF0000);
    addColor("green", 0x00FF00);
    addColor("blue", 0x0000FF);
    addColor("yellow", 0xFFFF00);
    addColor("purple", 0x800080);

    char input[100];
    while (1) {
        printf("Enter a color name: ");
        fgets(input, sizeof(input), stdin);

        int i;
        for (i = 0; i < numColors; i++) {
            if (strcmp(colors[i].name, input) == 0) {
                printf("Value: %06X\n", colors[i].value);
                break;
            }
        }

        if (i == numColors) {
            printf("Color not found.\n");
        }
    }

    return 0;
}