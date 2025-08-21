//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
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
    addColor("green", 0, 255, 0);
    addColor("blue", 0, 0, 255);
    addColor("yellow", 255, 255, 0);
    addColor("cyan", 0, 255, 255);
    addColor("magenta", 255, 0, 255);
    addColor("white", 255, 255, 255);
    addColor("black", 0, 0, 0);

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Convert RGB to color name\n");
        printf("2. Convert color name to RGB\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the RGB values (0-255): ");
                int r, g, b;
                scanf("%d %d %d", &r, &g, &b);
                char colorName[20];
                int index = -1;
                for(int i=0; i<numColors; i++) {
                    if(colors[i].red == r && colors[i].green == g && colors[i].blue == b) {
                        index = i;
                        break;
                    }
                }
                if(index == -1) {
                    printf("Color not found\n");
                } else {
                    strcpy(colorName, colors[index].name);
                    printf("Color name: %s\n", colorName);
                }
                break;
            case 2:
                printf("Enter the color name: ");
                scanf("%s", colorName);
                index = -1;
                for(int i=0; i<numColors; i++) {
                    if(strcmp(colors[i].name, colorName) == 0) {
                        index = i;
                        break;
                    }
                }
                if(index == -1) {
                    printf("Color not found\n");
                } else {
                    printf("RGB values: %d %d %d\n", colors[index].red, colors[index].green, colors[index].blue);
                }
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while(choice!= 3);

    return 0;
}