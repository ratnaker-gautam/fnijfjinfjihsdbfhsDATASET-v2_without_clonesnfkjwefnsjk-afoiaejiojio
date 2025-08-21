//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

struct color {
    char name[20];
    int red, green, blue;
};

int main() {
    struct color colors[MAX_COLORS];
    int num_colors = 0;
    char input[100];
    char *token;
    int i;

    // Initialize colors array with default values
    for (i = 0; i < MAX_COLORS; i++) {
        strcpy(colors[i].name, "undefined");
        colors[i].red = 0;
        colors[i].green = 0;
        colors[i].blue = 0;
    }

    // Read in color definitions from user
    printf("Enter color definitions (in format 'name red green blue'):\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        token = strtok(input, " ");
        if (token == NULL) {
            printf("Error: Invalid color definition\n");
            continue;
        }
        strcpy(colors[num_colors].name, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Error: Invalid color definition\n");
            continue;
        }
        colors[num_colors].red = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Error: Invalid color definition\n");
            continue;
        }
        colors[num_colors].green = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Error: Invalid color definition\n");
            continue;
        }
        colors[num_colors].blue = atoi(token);
        num_colors++;
    }

    // Convert color names to RGB values
    printf("Enter color name to convert to RGB value:\n");
    scanf("%s", input);
    for (i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, input) == 0) {
            printf("RGB value: %d %d %d\n", colors[i].red, colors[i].green, colors[i].blue);
            return 0;
        }
    }
    printf("Color not found\n");
    return 1;
}