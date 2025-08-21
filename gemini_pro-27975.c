//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: retro
// Retro Solar System Simulation
// by Artificial Intelligence

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Screen size
#define WIDTH 80
#define HEIGHT 25

// Star field
char stars[WIDTH][HEIGHT];

// Planets
struct planet {
    double x, y;
    double vx, vy;
    double mass;
    char symbol;
};

// Number of planets
#define NUM_PLANETS 9

// Planet data
struct planet planets[NUM_PLANETS] = {
    { 0.0, 0.0, 0.0, 0.0, 1.989e30, 'S' }, // Sun
    { 0.387, 0.0, 0.0, 12.44, 0.330e24, 'M' }, // Mercury
    { 0.723, 0.0, 0.0, 21.94, 4.86e24, 'V' }, // Venus
    { 1.0, 0.0, 0.0, 29.79, 5.97e24, 'E' }, // Earth
    { 1.524, 0.0, 0.0, 24.13, 0.642e24, 'M' }, // Mars
    { 5.2, 0.0, 0.0, 13.11, 1898e24, 'J' }, // Jupiter
    { 9.58, 0.0, 0.0, 9.7, 568e24, 'S' }, // Saturn
    { 19.22, 0.0, 0.0, 6.84, 86e24, 'U' }, // Uranus
    { 30.11, 0.0, 0.0, 5.43, 102e24, 'N' } // Neptune
};

// Initialize the star field
void init_stars() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            stars[i][j] = (rand() % 1000) < 10 ? '*' : ' ';
        }
    }
}

// Initialize the planets
void init_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = planets[i].x * WIDTH / 2 + WIDTH / 2;
        planets[i].y = planets[i].y * HEIGHT / 2 + HEIGHT / 2;
    }
}

// Update the positions of the planets
void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the force on the planet
        double fx = 0.0, fy = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = planets[j].mass * planets[i].mass / (r * r);
            fx += f * dx / r;
            fy += f * dy / r;
        }

        // Update the velocity of the planet
        planets[i].vx += fx / planets[i].mass;
        planets[i].vy += fy / planets[i].mass;

        // Update the position of the planet
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;

        // Wrap the planet around the screen
        if (planets[i].x < 0) planets[i].x += WIDTH;
        if (planets[i].x >= WIDTH) planets[i].x -= WIDTH;
        if (planets[i].y < 0) planets[i].y += HEIGHT;
        if (planets[i].y >= HEIGHT) planets[i].y -= HEIGHT;
    }
}

// Draw the star field
void draw_stars() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", stars[i][j]);
        }
    }
}

// Draw the planets
void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("\033[%d;%dH%c",
                (int)(planets[i].y + 0.5),
                (int)(planets[i].x + 0.5),
                planets[i].symbol);
    }
}

// Main loop
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the star field
    init_stars();

    // Initialize the planets
    init_planets();

    // Main loop
    while (1) {
        // Clear the screen
        printf("\033[2J");

        // Draw the star field
        draw_stars();

        // Update the positions of the planets
        update_planets();

        // Draw the planets
        draw_planets();

        // Sleep for 10 milliseconds
        usleep(10000);
    }

    return 0;
}