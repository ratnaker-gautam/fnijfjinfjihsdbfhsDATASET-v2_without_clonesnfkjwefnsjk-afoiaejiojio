//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} point;

void print_image(char image[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", image[j][i]);
        }
        printf("\n");
    }
}

void generate_random_pixel(char image[WIDTH][HEIGHT]) {
    point p;
    int x, y;

    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    } while (image[x][y] != ' ');

    image[x][y] = 'O';
}

int main() {
    char image[WIDTH][HEIGHT];
    srand(time(NULL));

    memset(image, ' ', sizeof(image));

    printf("Your pixel art canvas is:\n");
    print_image(image);

    for (int i = 0; i < 10; i++) {
        generate_random_pixel(image);
    }

    printf("\nAfter adding 10 random pixels, your pixel art looks like:\n");
    print_image(image);

    return 0;
}