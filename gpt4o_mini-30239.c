//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 32

void draw_pixel(int x, int y, char color, char canvas[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

void display_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
}

void clear_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

void draw_square(int x, int y, int size, char color, char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            draw_pixel(x + j, y + i, color, canvas);
        }
    }
}

void draw_circle(int x_center, int y_center, int radius, char color, char canvas[HEIGHT][WIDTH]) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y <= radius*radius) {
                draw_pixel(x_center + x, y_center + y, color, canvas);
            }
        }
    }
}

void random_shape(char canvas[HEIGHT][WIDTH]) {
    int shape_type = rand() % 2; // 0 for square, 1 for circle
    int x = rand() % (WIDTH - 5);
    int y = rand() % (HEIGHT - 5);
    char color = (rand() % 26) + 'A'; // Random color character from A-Z

    if (shape_type == 0) {
        int size = 2 + rand() % 5; // Random size between 2 and 6
        draw_square(x, y, size, color, canvas);
    } else {
        int radius = 1 + rand() % 3; // Random radius between 1 and 3
        draw_circle(x + 2, y + 2, radius, color, canvas); // Centering circle in square
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    char canvas[HEIGHT][WIDTH];
    int num_shapes = 5; // Number of shapes to draw

    clear_canvas(canvas);

    for (int i = 0; i < num_shapes; i++) {
        random_shape(canvas);
    }

    display_canvas(canvas);

    return 0;
}