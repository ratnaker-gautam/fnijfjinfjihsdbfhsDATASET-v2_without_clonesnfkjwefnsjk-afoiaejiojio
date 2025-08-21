//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR 1000

typedef struct {
    char name[20];
    int code;
} Color;

Color colors[MAX_COLOR];
int num_colors = 0;

void add_color(char* name, int code) {
    if (num_colors >= MAX_COLOR) {
        printf("Error: Too many colors.\n");
        exit(1);
    }
    strcpy(colors[num_colors].name, name);
    colors[num_colors].code = code;
    num_colors++;
}

int main() {
    add_color("red", 0xFF0000);
    add_color("green", 0x00FF00);
    add_color("blue", 0x0000FF);
    add_color("yellow", 0xFFFF00);
    add_color("purple", 0x800080);

    char input[100];
    while (1) {
        printf("Enter a color name or code (or type 'quit' to exit):\n");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        int i;
        for (i = 0; i < num_colors; i++) {
            if (strcmp(input, colors[i].name) == 0) {
                printf("%s: %06X\n", input, colors[i].code);
                break;
            }
        }
        if (i == num_colors) {
            int code;
            if (sscanf(input, "#%06X", &code)!= 1) {
                printf("Invalid color code.\n");
            } else {
                char name[20];
                sprintf(name, "#%06X", code);
                add_color(name, code);
                printf("%s: %06X\n", name, code);
            }
        }
    }

    return 0;
}