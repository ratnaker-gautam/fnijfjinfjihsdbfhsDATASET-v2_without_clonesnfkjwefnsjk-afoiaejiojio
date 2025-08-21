//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[MAX_COLORS];

int main() {
    int i, n;
    char input[100];

    for (i = 0; i < MAX_COLORS; i++) {
        sprintf(colors[i].name, "Color%d", i);
        colors[i].value = i;
    }

    while (1) {
        printf("Enter a color name or value (0-255): ");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) == 1 && input[0] >= '0' && input[0] <= '9') {
            n = atoi(input);
            if (n >= 0 && n <= 255) {
                for (i = 0; i < MAX_COLORS; i++) {
                    if (colors[i].value == n) {
                        printf("The color is %s.\n", colors[i].name);
                        break;
                    }
                }
            } else {
                printf("Invalid value.\n");
            }
        } else {
            for (i = 0; i < MAX_COLORS; i++) {
                if (strcmp(colors[i].name, input) == 0) {
                    printf("The color value is %d.\n", colors[i].value);
                    break;
                }
            }
        }
    }

    return 0;
}