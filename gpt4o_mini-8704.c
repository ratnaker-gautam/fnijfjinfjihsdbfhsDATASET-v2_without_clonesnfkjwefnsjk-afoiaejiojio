//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define WIDTH 20
#define HEIGHT 10
#define COLOR_COUNT 5

const char *colors[COLOR_COUNT] = {" ", "R", "G", "B", "Y"}; // White, Red, Green, Blue, Yellow

char canvas[HEIGHT][WIDTH];

// Function to initialize the canvas
void initialize_canvas() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to draw a pixel on the canvas
void draw_pixel(int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

// Function to print the canvas
void *print_canvas(void *arg) {
    while (1) {
        printf("\033[H\033[J"); // Clear the screen
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c ", canvas[i][j]);
            }
            printf("\n");
        }
        sleep(1); // Print frequency
    }
    return NULL;
}

// Function to handle user input asynchronously
void *user_input(void *arg) {
    char input[10];
    int x, y, color_choice;

    while (1) {
        printf("Enter pixel coordinates (x y) and color (0-4): ");
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d %d %d", &x, &y, &color_choice) == 3 &&
            color_choice >= 0 && color_choice < COLOR_COUNT) {
            draw_pixel(x, y, colors[color_choice][0]); // use first character for color
        } else {
            printf("Invalid input. Please enter in the format: x y color_index(0-4).\n");
        }
    }
    return NULL;
}

int main() {
    pthread_t print_thread, input_thread;

    initialize_canvas();

    // Create a thread for printing the canvas
    pthread_create(&print_thread, NULL, print_canvas, NULL);
    // Create a thread for user input
    pthread_create(&input_thread, NULL, user_input, NULL);

    // Wait for threads to complete (they never will in this case)
    pthread_join(print_thread, NULL);
    pthread_join(input_thread, NULL);

    return 0;
}