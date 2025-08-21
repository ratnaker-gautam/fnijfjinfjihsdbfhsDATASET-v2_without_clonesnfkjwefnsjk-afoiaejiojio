//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct {
    char color[8]; // 7 characters plus null terminator
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Canvas;

// Function to initialize the canvas with a default color
void initialize_canvas(Canvas* canvas, const char* default_color) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            snprintf(canvas->pixels[y][x].color, sizeof(canvas->pixels[y][x].color), "%s", default_color);
        }
    }
}

// Function to set a pixel color
void set_pixel(Canvas* canvas, int x, int y, const char* color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        snprintf(canvas->pixels[y][x].color, sizeof(canvas->pixels[y][x].color), "%s", color);
    }
}

// Function to print the pixel art canvas to the console
void print_canvas(const Canvas* canvas) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%s ", canvas->pixels[y][x].color);
        }
        printf("\n");
    }
}

// Function to generate random pixel colors
void generate_random_colors(Canvas* canvas) {
    const char* colors[] = {"#F00", "#0F0", "#00F", "#FF0", "#0FF", "#F0F", "#FFF", "#000"};
    int num_colors = sizeof(colors) / sizeof(colors[0]);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int random_index = rand() % num_colors;
            snprintf(canvas->pixels[y][x].color, sizeof(canvas->pixels[y][x].color), "%s", colors[random_index]);
        }
    }
}

// Function to draw a simple pattern on the canvas
void draw_pattern(Canvas* canvas) {
    const char* color = "#FF0"; // Yellow
    for (int i = 0; i < WIDTH; i++) {
        set_pixel(canvas, i, i, color);
        set_pixel(canvas, i, HEIGHT - 1 - i, color);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generator
    Canvas canvas;

    initialize_canvas(&canvas, "#000"); // Initialize canvas with black color
    printf("Initialized Canvas:\n");
    print_canvas(&canvas);

    generate_random_colors(&canvas); // Fill canvas with random colors
    printf("\nCanvas with Random Colors:\n");
    print_canvas(&canvas);

    draw_pattern(&canvas); // Draw a diagonal pattern on the canvas
    printf("\nCanvas After Drawing Pattern:\n");
    print_canvas(&canvas);

    return 0;
}