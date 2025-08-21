//LLAMA2-13B DATASET v1.0 Category: Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define a struct for a color
typedef struct {
    char name[20];
    int r, g, b;
} color_t;

// define a function to print a rainbow
void print_rainbow(void) {
    color_t colors[7] = {
        {"red", 255, 0, 0},
        {"orange", 255, 128, 0},
        {"yellow", 255, 255, 0},
        {"green", 0, 255, 0},
        {"blue", 0, 0, 255},
        {"indigo", 128, 0, 255},
        {"violet", 255, 0, 255}
    };

    for (int i = 0; i < 7; i++) {
        printf("%s %d, %d, %d\n", colors[i].name, colors[i].r, colors[i].g, colors[i].b);
    }
}

// define a function to generate a random color
color_t generate_color(void) {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    color_t color;
    strcpy(color.name, "random");
    color.r = r;
    color.g = g;
    color.b = b;
    return color;
}

int main(void) {
    srand(time(NULL));

    // print a rainbow
    print_rainbow();

    // generate 10 random colors and print them
    for (int i = 0; i < 10; i++) {
        color_t color = generate_color();
        printf("%s %d, %d, %d\n", color.name, color.r, color.g, color.b);
    }

    return 0;
}