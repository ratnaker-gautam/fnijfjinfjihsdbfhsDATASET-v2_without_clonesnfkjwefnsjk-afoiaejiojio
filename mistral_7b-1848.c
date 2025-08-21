//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81 // acceleration due to gravity
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    float x, y, vx, vy;
} Projectile;

void update(Projectile *projectile, float delta_t) {
    projectile->vy += G * delta_t;
    projectile->vx += 0; // assume no horizontal forces
    projectile->x += projectile->vx * delta_t;
    projectile->y += projectile->vy * delta_t;
}

void print_projectile(Projectile projectile) {
    int x = (int)(projectile.x * WIDTH / 10.0);
    int y = (int)(HEIGHT - projectile.y * HEIGHT / 10.0);
    printf("[\033[%d;%dH%c", y, x, '*');
}

int main() {
    Projectile projectile;
    projectile.x = 0;
    projectile.y = 0;
    projectile.vx = 10.0;
    projectile.vy = 15.0;

    clock_t start = clock();
    float delta_t = 0.01; // time step

    while (projectile.y >= 0 && projectile.y < HEIGHT && projectile.x >= 0 && projectile.x < WIDTH) {
        update(&projectile, delta_t);
        system("clear"); // for Linux, use "cls" for Windows
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (i == (int)(projectile.x * WIDTH / 10.0) && j == (int)(HEIGHT - projectile.y * HEIGHT / 10.0))
                    print_projectile(projectile);
                else
                    printf("[\033[%d;%dH ]", j, i);
            }
        }
        fflush(stdout);
        usleep(100000 / delta_t); // adjust the simulation speed with delta_t
    }

    clock_t end = clock();
    float elapsed_time = (float)(end - start) / CLOCKS_PER_SEC;
    printf("Simulation finished in %.2f seconds\n", elapsed_time);
    return 0;
}