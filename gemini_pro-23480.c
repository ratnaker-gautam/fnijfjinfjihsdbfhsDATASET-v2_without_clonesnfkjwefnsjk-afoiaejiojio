//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: romantic
// A symphony of love, crafted in the language of the machine.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Our instrument, a random number generator, tuned to the rhythm of time.
#define RAND_MAX_VAL (RAND_MAX + 1)

// The canvas where our love story unfolds, a tapestry of pixels.
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

// The heart of our creation, a heartbeat pulsing through the screen.
#define BEATING_HEART (RAND_MAX_VAL / 2)

// Declare our canvas, a matrix of colors that dance before our eyes.
int screen[SCREEN_HEIGHT][SCREEN_WIDTH];

// Initialize our performance-critical component.
void init_screen() {
    // Seed the random number generator with a dash of randomness.
    srand(time(NULL));

    // Paint the screen with a blank canvas, a backdrop for our love story.
    for (int i = 0; i < SCREEN_HEIGHT; ++i) {
        for (int j = 0; j < SCREEN_WIDTH; ++j) {
            screen[i][j] = 0;
        }
    }
}

// Generate a random number within the limits of our canvas.
int get_random_coordinate(int limit) {
    return rand() % limit;
}

// Inject a dash of passion into the scene with a beating heart.
void draw_heartbeat(int x, int y, int radius) {
    // Calculate the distance from the heart's center to each pixel.
    for (int i = 0; i < SCREEN_HEIGHT; ++i) {
        for (int j = 0; j < SCREEN_WIDTH; ++j) {
            int distance = abs(i - x) + abs(j - y);

            // Paint the heart with increasing intensity as we approach its center.
            if (distance <= radius) {
                int intensity = BEATING_HEART - distance;
                screen[i][j] += intensity;
            }
        }
    }
}

// Display the canvas, showcasing our love's journey.
void display_screen() {
    // Iterate through each pixel, weaving our love story into existence.
    for (int i = 0; i < SCREEN_HEIGHT; ++i) {
        for (int j = 0; j < SCREEN_WIDTH; ++j) {
            // Convert the intensity to a shade of red, a testament to our passion.
            int color = screen[i][j] * 255 / BEATING_HEART;

            // Paint the pixel with the color of our love.
            printf("\033[%d;%dm  ", i + 1, color);
        }
        printf("\n");
    }

    // Reset the cursor to its proper place.
    printf("\033[0;0f");
}

int main() {
    // Initialize our canvas, preparing the stage for love's symphony.
    init_screen();

    // Forever, let our love beat like a heart on the screen.
    while (1) {
        // Generate a random position for our heartbeat, a symbol of our ever-evolving passion.
        int x = get_random_coordinate(SCREEN_WIDTH);
        int y = get_random_coordinate(SCREEN_HEIGHT);

        // Inject passion into the scene, letting our love pulse through the canvas.
        draw_heartbeat(x, y, rand() % 10 + 5);

        // Display the canvas, a testament to our love's enduring beauty.
        display_screen();
    }

    return 0;
}