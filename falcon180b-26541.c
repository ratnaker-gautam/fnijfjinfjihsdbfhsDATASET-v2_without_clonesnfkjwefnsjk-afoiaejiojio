//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[16];
    int value;
} Color;

Color colors[MAX_COLORS];
int colorCount = 0;

void addColor(char *name, int value) {
    if (colorCount >= MAX_COLORS) {
        printf("Error: Maximum number of colors reached\n");
        exit(1);
    }
    strcpy(colors[colorCount].name, name);
    colors[colorCount++].value = value;
}

int main() {
    addColor("red", 0xff0000);
    addColor("green", 0x00ff00);
    addColor("blue", 0x0000ff);
    addColor("yellow", 0xffff00);
    addColor("orange", 0xffa500);
    addColor("purple", 0x800080);
    addColor("pink", 0xffc0cb);
    addColor("white", 0xffffff);
    addColor("black", 0x000000);

    char input[64];
    while (1) {
        printf("Enter a color name or value (press enter to quit): ");
        fgets(input, sizeof(input), stdin);
        if (input[0] == '\n') {
            break;
        }
        char *name = strtok(input, " ");
        int value = strtol(name, NULL, 16);
        Color *color = NULL;
        for (int i = 0; i < colorCount; i++) {
            if (value == colors[i].value) {
                color = &colors[i];
                break;
            }
        }
        if (color == NULL) {
            printf("Unknown color\n");
        } else {
            printf("Color name: %s\n", color->name);
            printf("Color value: %06x\n", color->value);
        }
    }

    return 0;
}