//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: future-proof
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

void addColor(char *name, int value) {
    if (numColors >= MAX_COLORS) {
        printf("Error: Too many colors.\n");
        exit(1);
    }
    strcpy(colors[numColors].name, name);
    colors[numColors].value = value;
    numColors++;
}

int main() {
    // Add some default colors
    addColor("red", 0xFF0000);
    addColor("green", 0x00FF00);
    addColor("blue", 0x0000FF);

    // Read in more colors from a file
    FILE *fp = fopen("colors.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open colors.txt.\n");
        exit(1);
    }
    char line[80];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *name = strtok(line, " \t\r\n");
        char *valueStr = strtok(NULL, " \t\r\n");
        int value = strtol(valueStr, NULL, 16);
        addColor(name, value);
    }
    fclose(fp);

    // Convert a color name to its value
    char colorName[20];
    printf("Enter a color name: ");
    scanf("%s", colorName);
    Color *color = NULL;
    for (int i = 0; i < numColors; i++) {
        if (strcmp(colors[i].name, colorName) == 0) {
            color = &colors[i];
            break;
        }
    }
    if (color == NULL) {
        printf("Error: Unknown color.\n");
        exit(1);
    }
    printf("Value: %06X\n", color->value);

    return 0;
}