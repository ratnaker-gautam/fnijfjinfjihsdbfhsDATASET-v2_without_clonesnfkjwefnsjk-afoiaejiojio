//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 50
#define PLANET_RADIUS 5
#define TIME_STEP 100000 // in microseconds
#define WIDTH 800
#define HEIGHT 600

typedef struct {
    char name[20];
    double distance; // distance from the sun in pixels
    double angle;    // current angle for orbit
    double speed;    // angular speed in radians per time unit
    char *symbol;
} Planet;

void draw(char *canvas, int width, int height, Planet planets[]) {
    // Clear the canvas
    for (int i = 0; i < width * height; ++i) {
        canvas[i] = ' ';
    }
    
    // Draw the sun
    int sun_x = width / 2;
    int sun_y = height / 2;
    for (int i = -SUN_RADIUS; i <= SUN_RADIUS; i++) {
        for (int j = -SUN_RADIUS; j <= SUN_RADIUS; j++) {
            if (i * i + j * j <= SUN_RADIUS * SUN_RADIUS) {
                int x = sun_x + i;
                int y = sun_y + j;
                if (x >= 0 && x < width && y >= 0 && y < height) {
                    canvas[y * width + x] = 'O'; // Sun
                }
            }
        }
    }

    // Draw planets
    for (int i = 0; i < NUM_PLANETS; ++i) {
        int planet_x = sun_x + (int)(planets[i].distance * cos(planets[i].angle));
        int planet_y = sun_y + (int)(planets[i].distance * sin(planets[i].angle));
        if (planet_x >= 0 && planet_x < width && planet_y >= 0 && planet_y < height) {
            canvas[planet_y * width + planet_x] = planets[i].symbol[0]; // First char of symbol
        }
    }

    // Print canvas
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            putchar(canvas[y * width + x]);
        }
        putchar('\n');
    }
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

int main() {
    // Create canvas
    char *canvas = (char *)malloc(WIDTH * HEIGHT);
    if (canvas == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Initialize planets
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 80, 0, 0.02, "M"},
        {"Venus", 120, 0, 0.01, "V"},
        {"Earth", 160, 0, 0.008, "E"},
        {"Mars", 200, 0, 0.006, "R"},
        {"Jupiter", 280, 0, 0.004, "J"},
        {"Saturn", 320, 0, 0.003, "S"},
        {"Uranus", 370, 0, 0.002, "U"},
        {"Neptune", 420, 0, 0.001, "N"}
    };

    // Simulation loop
    while (1) {
        draw(canvas, WIDTH, HEIGHT, planets);
        update_planets(planets);
        usleep(TIME_STEP); // Sleep to create animation effect
        printf("\033[H\033[J"); // Clear terminal
    }

    free(canvas);
    return 0;
}