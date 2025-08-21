//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: modular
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
    int choice, i;

    for (i = 0; i < MAX_COLORS; i++) {
        strcpy(colors[i].name, "");
        colors[i].value = -1;
    }

    printf("Enter the number of colors you want to define: ");
    scanf("%d", &choice);

    printf("Enter the name and value of each color (name value):\n");
    for (i = 0; i < choice; i++) {
        scanf("%s %d", colors[i].name, &colors[i].value);
    }

    char input[20];
    while (1) {
        printf("Enter a color name or type 'exit' to quit: ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        int found = 0;
        for (i = 0; i < MAX_COLORS; i++) {
            if (strcmp(colors[i].name, input) == 0) {
                printf("%s = %d\n", input, colors[i].value);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("%s not found\n", input);
        }
    }

    return 0;
}