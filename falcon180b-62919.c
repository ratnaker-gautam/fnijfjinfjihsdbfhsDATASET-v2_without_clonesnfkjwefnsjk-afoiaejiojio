//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 256
#define MAX_COLOR_NAME_LEN 64

struct color_t {
    char name[MAX_COLOR_NAME_LEN];
    int hex;
};

struct color_t colors[MAX_COLORS];

void init_colors() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].hex = i;
        sprintf(colors[i].name, "color%d", i);
    }
}

int main(int argc, char **argv) {
    int i, j, num_colors;
    char input[MAX_COLOR_NAME_LEN];
    int red, green, blue;

    init_colors();

    printf("Enter number of colors to generate: ");
    scanf("%d", &num_colors);

    for (i = 0; i < num_colors; i++) {
        printf("Color %d name: ", i + 1);
        scanf("%s", input);
        strcpy(colors[i].name, input);

        printf("Enter red value (0-255): ");
        scanf("%d", &red);
        printf("Enter green value (0-255): ");
        scanf("%d", &green);
        printf("Enter blue value (0-255): ");
        scanf("%d", &blue);

        colors[i].hex = (red << 16) | (green << 8) | blue;
    }

    printf("\nColor table:\n");
    for (i = 0; i < MAX_COLORS; i++) {
        printf("%-40s %6d\n", colors[i].name, colors[i].hex);
    }

    return 0;
}