//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 10
#define MAX_COLOR_NAME_LENGTH 50

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    int red;
    int green;
    int blue;
} Color;

Color colors[MAX_COLORS];
int numColors = 0;

void addColor(char* name, int red, int green, int blue) {
    if (numColors >= MAX_COLORS) {
        printf("Error: Maximum number of colors reached.\n");
        exit(1);
    }

    strncpy(colors[numColors].name, name, MAX_COLOR_NAME_LENGTH);
    colors[numColors].red = red;
    colors[numColors].green = green;
    colors[numColors].blue = blue;

    numColors++;
}

int findColor(char* name) {
    for (int i = 0; i < numColors; i++) {
        if (strcmp(colors[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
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

    int choice;
    do {
        printf("Color Code Converter\n");
        printf("1. Convert RGB to color name\n");
        printf("2. Convert color name to RGB\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter red value: ");
            scanf("%d", &colors[numColors].red);
            printf("Enter green value: ");
            scanf("%d", &colors[numColors].green);
            printf("Enter blue value: ");
            scanf("%d", &colors[numColors].blue);
            strcpy(colors[numColors].name, "unknown");
            numColors++;
            break;
        case 2:
            printf("Enter color name: ");
            scanf("%s", colors[numColors].name);
            colors[numColors].red = 0;
            colors[numColors].green = 0;
            colors[numColors].blue = 0;
            numColors++;
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 3);

    return 0;
}