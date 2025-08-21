//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define WIDTH 80
#define HEIGHT 25

typedef struct {
    double x;
    double y;
    double mass;
    double dx;
    double dy;
} Planet;

Planet planets[] = {
    {0, 0, 1e24, 0, 0},
    {3e8, 0, 1e23, 0, -10000},
    {-3e8, 0, 1e23, 0, 10000},
};

void calculate_forces() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i == j) continue;

            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (distance * distance);

            planets[i].dx += force * dx / distance;
            planets[i].dy += force * dy / distance;
        }
    }
}

void update_positions() {
    for (int i = 0; i < 3; i++) {
        planets[i].x += planets[i].dx;
        planets[i].y += planets[i].dy;
    }
}

void print_screen() {
    char screen[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[x][y] = ' ';
        }
    }

    for (int i = 0; i < 3; i++) {
        int x = (int)(planets[i].x / 1e8) + WIDTH / 2;
        int y = (int)(planets[i].y / 1e8) + HEIGHT / 2;
        screen[x][y] = '*';
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[x][y]);
        }
        printf("\n");
    }
}

int main() {
    for (int i = 0; i < 10000; i++) {
        calculate_forces();
        update_positions();
        print_screen();
    }

    return 0;
}