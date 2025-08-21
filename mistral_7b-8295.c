//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define N 2
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    double x, y, mass;
} planet;

double distance(planet p1, planet p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void grav_force(planet *p1, planet *p2) {
    double G = 6.67e-11;
    double d = distance(*p1, *p2);
    double f = G * p2->mass / (d * d);

    p1->x += f * (p2->x - p1->x) / d;
    p1->y += f * (p2->y - p1->y) / d;
}

int main() {
    planet planets[N];

    for (int i = 0; i < N; i++) {
        planets[i].x = rand() % WIDTH;
        planets[i].y = rand() % HEIGHT;
        planets[i].mass = rand() % 1000 + 1;
    }

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            grav_force(&planets[i], &planets[j]);
        }
    }

    int steps = 1000;

    for (int i = 0; i < steps; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                if (j != k) {
                    grav_force(&planets[j], &planets[k]);
                }
            }
        }

        printf("\033[H");
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                double d = 1000;
                int p = -1;

                for (int l = 0; l < N; l++) {
                    if (j >= planets[l].x - d && j <= planets[l].x + d &&
                        k >= planets[l].y - d && k <= planets[l].y + d) {
                        p = l;
                        break;
                    }
                }

                if (p != -1) {
                    printf(" %c", planets[p].mass > 500 ? '+' : '-');
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        usleep(100000);
        system("clear");
    }

    return 0;
}