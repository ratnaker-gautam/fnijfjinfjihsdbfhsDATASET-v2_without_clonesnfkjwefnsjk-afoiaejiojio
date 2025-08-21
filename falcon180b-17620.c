//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COLORS 1000
#define MAX_COLOR_NAME_LENGTH 100

struct Color {
    char name[MAX_COLOR_NAME_LENGTH];
    int red;
    int green;
    int blue;
};

int main() {
    int numColors = 0;
    struct Color colors[MAX_COLORS];
    char input[MAX_COLOR_NAME_LENGTH];
    int red, green, blue;
    int i;

    // Initialize all colors to black
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].red = 0;
        colors[i].green = 0;
        colors[i].blue = 0;
        strcpy(colors[i].name, "black");
    }

    while (1) {
        printf("\nEnter a color name (or type 'quit' to exit): ");
        scanf("%s", input);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        if (numColors >= MAX_COLORS) {
            printf("Error: Maximum number of colors reached.\n");
            continue;
        }

        printf("Enter red value (0-255): ");
        scanf("%d", &red);
        printf("Enter green value (0-255): ");
        scanf("%d", &green);
        printf("Enter blue value (0-255): ");
        scanf("%d", &blue);

        strcpy(colors[numColors].name, input);
        colors[numColors].red = red;
        colors[numColors].green = green;
        colors[numColors].blue = blue;
        numColors++;
    }

    printf("\nColor table:\n");
    for (i = 0; i < numColors; i++) {
        printf("%s (%d, %d, %d)\n", colors[i].name, colors[i].red, colors[i].green, colors[i].blue);
    }

    return 0;
}