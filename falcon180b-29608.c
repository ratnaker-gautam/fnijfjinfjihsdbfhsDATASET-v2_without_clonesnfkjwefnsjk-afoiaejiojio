//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 100

struct color_code {
    char name[20];
    int hex;
    int rgb[3];
};

int main() {
    int n, i;
    char input[20];
    struct color_code colors[MAX_COLORS];

    for (n = 0; n < MAX_COLORS; n++) {
        strcpy(colors[n].name, "");
        colors[n].hex = -1;
        for (i = 0; i < 3; i++)
            colors[n].rgb[i] = -1;
    }

    printf("Enter the number of colors to convert: ");
    scanf("%d", &n);

    printf("Enter the names of the colors (one at a time):\n");
    for (i = 0; i < n; i++) {
        scanf("%s", input);
        strcpy(colors[i].name, input);
    }

    printf("Enter the hex codes for the colors (one at a time):\n");
    for (i = 0; i < n; i++) {
        if (scanf("%s", input)!= 1 || strlen(input)!= 6 || input[0]!= '#') {
            printf("Invalid hex code!\n");
            exit(1);
        }
        colors[i].hex = strtol(input + 1, NULL, 16);
    }

    printf("Enter the RGB values for the colors (one at a time):\n");
    for (i = 0; i < n; i++) {
        if (scanf("%d %d %d", &colors[i].rgb[0], &colors[i].rgb[1], &colors[i].rgb[2])!= 3) {
            printf("Invalid RGB values!\n");
            exit(1);
        }
    }

    printf("Enter the color code you want to convert:\n");
    if (scanf("%s", input)!= 1 || strlen(input)!= 6 || input[0]!= '#') {
        printf("Invalid color code!\n");
        exit(1);
    }

    int code = strtol(input + 1, NULL, 16);

    for (i = 0; i < n; i++) {
        if (colors[i].hex == code) {
            printf("Color name: %s\n", colors[i].name);
            printf("RGB values: %d %d %d\n", colors[i].rgb[0], colors[i].rgb[1], colors[i].rgb[2]);
            printf("Hex code: #%06X\n", colors[i].hex);
            return 0;
        }
    }

    printf("Color not found!\n");
    return 0;
}