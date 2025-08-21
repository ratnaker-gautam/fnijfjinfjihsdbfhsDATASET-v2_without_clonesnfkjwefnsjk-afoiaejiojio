//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int red, green, blue;
} color_t;

int main() {
    color_t colors[MAX_COLORS];
    int num_colors = 0;
    char input[80];
    char *token;

    printf("Enter color names and their corresponding RGB values (in the format \"color_name = R,G,B\"), one per line:\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        token = strtok(input, " =\n");
        if (token == NULL) {
            continue;
        }
        strcpy(colors[num_colors].name, token);
        token = strtok(NULL, " =\n");
        if (token == NULL) {
            printf("Invalid input: %s\n", input);
            continue;
        }
        colors[num_colors].red = atoi(token);
        token = strtok(NULL, " =\n");
        if (token == NULL) {
            printf("Invalid input: %s\n", input);
            continue;
        }
        colors[num_colors].green = atoi(token);
        token = strtok(NULL, " =\n");
        if (token == NULL) {
            printf("Invalid input: %s\n", input);
            continue;
        }
        colors[num_colors].blue = atoi(token);
        num_colors++;
    }

    printf("Enter a color name to convert:\n");
    scanf("%s", input);
    token = strtok(input, " ");
    if (token == NULL) {
        printf("Invalid input: %s\n", input);
        return 1;
    }

    int i;
    for (i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, token) == 0) {
            printf("RGB value: %d, %d, %d\n", colors[i].red, colors[i].green, colors[i].blue);
            return 0;
        }
    }

    printf("Color not found\n");
    return 1;
}