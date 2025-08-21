//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

struct color {
    char name[20];
    unsigned char red, green, blue;
};

int main() {
    struct color colors[MAX_COLORS];
    int num_colors = 0;
    char input[100];
    char *token;

    // Initialize colors array with default values
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].red = 0;
        colors[i].green = 0;
        colors[i].blue = 0;
        strcpy(colors[i].name, "unknown");
    }

    // Read input from user
    printf("Enter color names and their RGB values separated by spaces:\n");
    scanf("%[^\n]", input);

    // Parse input and add colors to array
    token = strtok(input, " ");
    while (token!= NULL) {
        if (num_colors >= MAX_COLORS) {
            printf("Too many colors! Maximum is %d.\n", MAX_COLORS);
            exit(1);
        }
        strcpy(colors[num_colors].name, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input format: %s\n", input);
            exit(1);
        }
        colors[num_colors].red = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input format: %s\n", input);
            exit(1);
        }
        colors[num_colors].green = atoi(token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input format: %s\n", input);
            exit(1);
        }
        colors[num_colors].blue = atoi(token);
        num_colors++;
        token = strtok(NULL, " ");
    }

    // Print color names and their RGB values
    printf("\nColor Name\tRGB Value\n");
    for (int i = 0; i < num_colors; i++) {
        printf("%-20s\t%d, %d, %d\n", colors[i].name, colors[i].red, colors[i].green, colors[i].blue);
    }

    return 0;
}