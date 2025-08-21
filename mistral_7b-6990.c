//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLOR_LEN 50
#define NUM_COLORS 12

typedef struct {
    char name[MAX_COLOR_LEN];
    int r;
    int g;
    int b;
} Color;

Color colors[NUM_COLORS] = {
    {"Red", 255, 0, 0},
    {"Green", 0, 255, 0},
    {"Blue", 0, 0, 255},
    {"Cyan", 0, 255, 255},
    {"Magenta", 255, 0, 255},
    {"Yellow", 255, 255, 0},
    {"Gray", 128, 128, 128},
    {"Pink", 255, 192, 203},
    {"Brown", 165, 42, 42},
    {"Lime", 0, 255, 0},
    {"Orange", 255, 165, 0},
    {"Purple", 128, 0, 128}
};

int getIndex(char* colorName) {
    int i;
    for (i = 0; i < NUM_COLORS; i++)
        if (strcmp(colorName, colors[i].name) == 0)
            return i;
    return -1;
}

int main() {
    char input[MAX_COLOR_LEN];
    int index, r, g, b;

    while (1) {
        printf("Enter a color name or type 'exit' to quit: ");
        fgets(input, MAX_COLOR_LEN, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
            break;

        index = getIndex(input);
        if (index == -1) {
            printf("Invalid color name.\n");
            continue;
        }

        r = colors[index].r;
        g = colors[index].g;
        b = colors[index].b;

        printf("The RGB values for '%s' are: R=%d, G=%d, B=%d\n", input, r, g, b);
    }

    return 0;
}