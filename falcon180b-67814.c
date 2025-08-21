//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PLANET_NUM 10
#define GRAVITY 0.01
#define PLANET_RADIUS 10.0
#define TIME_STEP 0.01

typedef struct {
    double x, y, vx, vy, ax, ay;
} Planet;

void init_planet(Planet *p, double x, double y) {
    p->x = x;
    p->y = y;
    p->vx = (rand() % 100 - 50) / 100.0;
    p->vy = (rand() % 100 - 50) / 100.0;
    p->ax = p->vy;
    p->ay = -p->vx;
}

void update_planet(Planet *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->ax += GRAVITY * dt;
    p->ay -= GRAVITY * dt;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

int main() {
    srand(time(NULL));
    Planet planets[PLANET_NUM];
    for (int i = 0; i < PLANET_NUM; i++) {
        init_planet(&planets[i], rand() % 800 + 1, rand() % 600 + 1);
    }
    while (1) {
        for (int i = 0; i < PLANET_NUM - 1; i++) {
            for (int j = i + 1; j < PLANET_NUM; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dist = sqrt(dx * dx + dy * dy);
                if (dist < PLANET_RADIUS * 2) {
                    double angle = atan2(dy, dx);
                    planets[i].ax += GRAVITY * cos(angle);
                    planets[i].ay -= GRAVITY * sin(angle);
                    planets[j].ax -= GRAVITY * cos(angle);
                    planets[j].ay += GRAVITY * sin(angle);
                }
            }
        }
        for (int i = 0; i < PLANET_NUM; i++) {
            update_planet(&planets[i], TIME_STEP);
        }
        system("clear");
        for (int i = 0; i < PLANET_NUM; i++) {
            printf("%.2f %.2f\n", planets[i].x, planets[i].y);
        }
        sleep(1);
    }
    return 0;
}