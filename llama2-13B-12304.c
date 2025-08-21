//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

// Define the colors used in the simulation
#define COLOR_CLEAR 0x00000000
#define COLOR_SKY_BLUE 0x00808080
#define COLOR_CLOUD_WHITE 0xFFFFFFFF
#define COLOR_CLOUD_GRAY 0x80808080
#define COLOR_RAIN_BLUE 0x00408080
#define COLOR_THUNDER_GRAY 0x80808080

// Define the variables used in the simulation
int main() {
    // Initialize the screen dimensions
    int screen_width = WIDTH;
    int screen_height = HEIGHT;

    // Initialize the canvas
    char canvas[screen_width * screen_height];

    // Initialize the time
    int current_time = 0;

    // Initialize the weather conditions
    int weather = 0;

    // Initialize the clouds
    int cloud_coverage = 0;

    // Initialize the rain
    int rain = 0;

    // Initialize the thunder
    int thunder = 0;

    // Main loop
    while (1) {
        // Clear the screen
        printf("%c", COLOR_CLEAR);

        // Draw the sky
        for (int y = 0; y < screen_height; y++) {
            for (int x = 0; x < screen_width; x++) {
                if (y > 0 && y % 20 == 0) {
                    canvas[x + y * screen_width] = COLOR_SKY_BLUE;
                } else {
                    canvas[x + y * screen_width] = COLOR_CLEAR;
                }
            }
        }

        // Draw the clouds
        for (int i = 0; i < 10; i++) {
            int x = rand() % screen_width;
            int y = rand() % screen_height;
            canvas[x + y * screen_width] = COLOR_CLOUD_WHITE;
            if (rand() % 2 == 0) {
                canvas[x + y * screen_width] = COLOR_CLOUD_GRAY;
            }
        }

        // Draw the rain
        for (int i = 0; i < 5; i++) {
            int x = rand() % screen_width;
            int y = rand() % screen_height;
            canvas[x + y * screen_width] = COLOR_RAIN_BLUE;
        }

        // Draw the thunder
        for (int i = 0; i < 3; i++) {
            int x = rand() % screen_width;
            int y = rand() % screen_height;
            canvas[x + y * screen_width] = COLOR_THUNDER_GRAY;
        }

        // Update the time
        current_time++;

        // Update the weather conditions
        if (current_time % 2 == 0) {
            weather = 1;
        } else {
            weather = 0;
        }

        // Update the clouds
        if (current_time % 10 == 0) {
            cloud_coverage++;
            if (cloud_coverage == 10) {
                cloud_coverage = 0;
            }
        }

        // Update the rain
        if (current_time % 5 == 0) {
            rain++;
            if (rain == 5) {
                rain = 0;
            }
        }

        // Update the thunder
        if (current_time % 3 == 0) {
            thunder++;
            if (thunder == 3) {
                thunder = 0;
            }
        }

        // Print the current time and weather conditions
        printf("%d %s\n", current_time, weather ? "sunny" : "rainy");

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}