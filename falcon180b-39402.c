//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 1000

struct color {
    char name[20];
    int red;
    int green;
    int blue;
};

int main() {
    int i, n;
    char input[100];
    struct color colors[MAX_COLORS];

    printf("Welcome to the Cyberpunk Color Code Converter!\n");

    for(i=0; i<MAX_COLORS; i++) {
        colors[i].red = 0;
        colors[i].green = 0;
        colors[i].blue = 0;
        strcpy(colors[i].name, "");
    }

    printf("Enter the number of colors you want to convert: ");
    scanf("%d", &n);

    for(i=0; i<n; i++) {
        printf("Enter the name of color %d: ", i+1);
        scanf("%s", input);
        strcpy(colors[i].name, input);

        printf("Enter the red value for %s (0-255): ", colors[i].name);
        scanf("%d", &colors[i].red);

        printf("Enter the green value for %s (0-255): ", colors[i].name);
        scanf("%d", &colors[i].green);

        printf("Enter the blue value for %s (0-255): ", colors[i].name);
        scanf("%d", &colors[i].blue);
    }

    printf("\n");
    printf("Color\t\tRed\tGreen\tBlue\n");
    printf("------------------------------\n");

    for(i=0; i<n; i++) {
        printf("%s\t\t%d\t%d\t%d\n", colors[i].name, colors[i].red, colors[i].green, colors[i].blue);
    }

    return 0;
}