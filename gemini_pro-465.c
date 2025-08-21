//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define EPS 1e-6     // Tolerance for distance comparison
#define DT 3600      // Time step (s)
#define T 3600 * 24 // Total simulation time (s)
#define M_EARTH 5.972e24 // Mass of Earth (kg)
#define R_EARTH 6.371e6  // Radius of Earth (m)

typedef struct {
    double mass;
    double x, y;
    double vx, vy;
} Body;

Body earth = {
    .mass = M_EARTH,
    .x = 0,
    .y = 0,
    .vx = 0,
    .vy = 0,
};

void update_velocity(Body *body, double ax, double ay) {
    body->vx += DT * ax;
    body->vy += DT * ay;
}

void update_position(Body *body) {
    body->x += DT * body->vx;
    body->y += DT * body->vy;
}

void calculate_force(Body *body1, Body *body2, double *f_x, double *f_y) {
    double dx = (body1->x - body2->x);
    double dy = (body1->y - body2->y);
    double r2 = dx * dx + dy * dy;
    double r3 = r2 * sqrt(r2);

    *f_x = G * body1->mass * body2->mass * dx / r3;
    *f_y = G * body1->mass * body2->mass * dy / r3;
}

int main() {
    Body rocket = {
        .mass = 1000,
        .x = R_EARTH + 100000,
        .y = 0,
        .vx = 0,
        .vy = 1000,
    };

    Body moon = {
        .mass = 7.348e22,
        .x = 3.844e8,
        .y = 0,
        .vx = 0,
        .vy = 1200,
    };

    FILE *fp = fopen("trajectory.csv", "w");
    fprintf(fp, "Time,x (m),y (m),vx (m/s),vy (m/s),dx (m),dy (m)\n");

    double time = 0;
    while (time < T) {
        double f_earth_rocket_x, f_earth_rocket_y;
        double f_earth_moon_x, f_earth_moon_y;
        double f_moon_earth_x, f_moon_earth_y;
        double f_moon_rocket_x, f_moon_rocket_y;

        calculate_force(&earth, &rocket, &f_earth_rocket_x, &f_earth_rocket_y);
        calculate_force(&earth, &moon, &f_earth_moon_x, &f_earth_moon_y);
        calculate_force(&moon, &earth, &f_moon_earth_x, &f_moon_earth_y);
        calculate_force(&moon, &rocket, &f_moon_rocket_x, &f_moon_rocket_y);

        double a_rocket_x = (f_earth_rocket_x + f_moon_rocket_x) / rocket.mass;
        double a_rocket_y = (f_earth_rocket_y + f_moon_rocket_y) / rocket.mass;
        double a_moon_x = (f_earth_moon_x + f_moon_earth_x) / moon.mass;
        double a_moon_y = (f_earth_moon_y + f_moon_earth_y) / moon.mass;

        update_velocity(&rocket, a_rocket_x, a_rocket_y);
        update_velocity(&moon, a_moon_x, a_moon_y);

        update_position(&rocket);
        update_position(&moon);

        fprintf(fp, "%.2fs,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                time, rocket.x, rocket.y, rocket.vx, rocket.vy,
                rocket.x - moon.x, rocket.y - moon.y);

        time += DT;
    }

    fclose(fp);

    return 0;
}