//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAME_LENGTH 50
#define MAX_COLOR_CODE_LENGTH 8
#define NUM_COLORS 256

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    char code[MAX_COLOR_CODE_LENGTH];
} Color;

Color colors[NUM_COLORS];

void initializeColors() {
    int i;
    for (i = 0; i < NUM_COLORS; i++) {
        sprintf(colors[i].code, "#%06X", i);
        sprintf(colors[i].name, "Color %d", i);
    }
}

int main() {
    initializeColors();
    char input[MAX_COLOR_NAME_LENGTH];
    char *code;
    int colorIndex;

    while (1) {
        printf("Enter a color name or code: ");
        scanf("%s", input);

        if (strlen(input) == 6 && input[0] == '#') {
            // Input is a color code
            code = input;
        } else {
            // Input is a color name
            colorIndex = -1;
            for (int i = 0; i < NUM_COLORS; i++) {
                if (strcmp(input, colors[i].name) == 0) {
                    colorIndex = i;
                    break;
                }
            }
            if (colorIndex == -1) {
                printf("Invalid color name\n");
                continue;
            }
            code = colors[colorIndex].code;
        }

        printf("Color code: %s\n", code);
        printf("Color name: %s\n", colors[atoi(code) % NUM_COLORS].name);
    }

    return 0;
}