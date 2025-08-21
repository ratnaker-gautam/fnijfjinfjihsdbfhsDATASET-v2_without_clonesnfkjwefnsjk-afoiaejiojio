//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 16

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[MAX_COLORS];

void init_colors() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        strcpy(colors[i].name, "Color ");
        sprintf(&colors[i].name[6], "%d", i + 1);
        colors[i].value = i;
    }
}

int main() {
    int choice, color_index;
    char input[50];

    init_colors();

    while (1) {
        printf("\n");
        printf("=== C Color Code Converter ===\n");
        printf("1. Convert Color Name to Code\n");
        printf("2. Convert Color Code to Name\n");
        printf("3. Exit\n");
        printf("\n");

        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Color Name: ");
            scanf("%s", input);

            color_index = -1;
            for (int i = 0; i < MAX_COLORS; i++) {
                if (strcmp(input, colors[i].name) == 0) {
                    color_index = i;
                    break;
                }
            }

            if (color_index == -1) {
                printf("Invalid Color Name\n");
            } else {
                printf("Color Code: %d\n", colors[color_index].value);
            }
            break;

        case 2:
            printf("Enter Color Code: ");
            scanf("%d", &color_index);

            if (color_index >= 0 && color_index < MAX_COLORS) {
                printf("Color Name: %s\n", colors[color_index].name);
            } else {
                printf("Invalid Color Code\n");
            }
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid Choice\n");
        }
    }

    return 0;
}