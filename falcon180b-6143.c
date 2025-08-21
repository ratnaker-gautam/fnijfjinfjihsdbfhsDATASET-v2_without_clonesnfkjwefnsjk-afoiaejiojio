//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[10];
    int value;
} Color;

Color colors[MAX_COLORS];
int num_colors = 0;

void init_colors() {
    memset(colors, 0, sizeof(colors));
    strcpy(colors[0].name, "black");
    colors[0].value = 0x000000;
    ++num_colors;

    strcpy(colors[1].name, "white");
    colors[1].value = 0xFFFFFF;
    ++num_colors;

    strcpy(colors[2].name, "red");
    colors[2].value = 0xFF0000;
    ++num_colors;

    strcpy(colors[3].name, "green");
    colors[3].value = 0x00FF00;
    ++num_colors;

    strcpy(colors[4].name, "blue");
    colors[4].value = 0x0000FF;
    ++num_colors;
}

int main() {
    init_colors();

    int choice;
    do {
        printf("\nColor Code Converter\n");
        printf("1. Convert hex to RGB\n");
        printf("2. Convert RGB to hex\n");
        printf("3. Add custom color\n");
        printf("4. Display all colors\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter hex color code: ");
                char hex[7];
                scanf("%s", hex);
                int rgb = strtol(hex, NULL, 16);
                printf("RGB value: %d\n", rgb);
                break;

            case 2:
                printf("Enter RGB color values (separated by spaces): ");
                int r, g, b;
                scanf("%d %d %d", &r, &g, &b);
                printf("Hex color code: %06X\n", (r << 16) | (g << 8) | b);
                break;

            case 3:
                printf("Enter color name: ");
                char name[10];
                scanf("%s", name);
                int i;
                for (i = 0; i < num_colors; ++i) {
                    if (strcmp(colors[i].name, name) == 0) {
                        printf("Color already exists!\n");
                        break;
                    }
                }
                if (i == num_colors) {
                    strcpy(colors[num_colors].name, name);
                    printf("Enter hex color code: ");
                    char hex[7];
                    scanf("%s", hex);
                    colors[num_colors].value = strtol(hex, NULL, 16);
                    ++num_colors;
                }
                break;

            case 4:
                printf("All colors:\n");
                for (int i = 0; i < num_colors; ++i) {
                    printf("%s - %06X\n", colors[i].name, colors[i].value);
                }
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 5);

    return 0;
}