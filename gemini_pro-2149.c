//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000

#define SUN_RADIUS 100
#define EARTH_RADIUS 10
#define MOON_RADIUS 5

#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24
#define MOON_MASS 7.348e22

#define G 6.674e-11

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    double radius;
} celestial_body;

celestial_body sun = {
    .x = WIDTH / 2,
    .y = HEIGHT / 2,
    .vx = 0,
    .vy = 0,
    .mass = SUN_MASS,
    .radius = SUN_RADIUS
};

celestial_body earth = {
    .x = WIDTH / 2 + 100,
    .y = HEIGHT / 2,
    .vx = 0,
    .vy = 300,
    .mass = EARTH_MASS,
    .radius = EARTH_RADIUS
};

celestial_body moon = {
    .x = WIDTH / 2 + 100,
    .y = HEIGHT / 2 - 10,
    .vx = 0,
    .vy = 200,
    .mass = MOON_MASS,
    .radius = MOON_RADIUS
};

void calculate_force(celestial_body *body1, celestial_body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * body1->mass * body2->mass / (r * r);
    body1->vx += f * dx / body1->mass;
    body1->vy += f * dy / body1->mass;
    body2->vx -= f * dx / body2->mass;
    body2->vy -= f * dy / body2->mass;
}

void update_position(celestial_body *body) {
    body->x += body->vx;
    body->y += body->vy;
}

void draw_body(celestial_body *body, FILE *fp) {
    fprintf(fp, "<circle cx=\"%f\" cy=\"%f\" r=\"%f\" fill=\"%s\"/>\n", body->x, body->y, body->radius, body->mass == SUN_MASS ? "yellow" : "blue");
}

int main() {
    FILE *fp = fopen("solar_system.svg", "w");
    fprintf(fp, "<svg width=\"%d\" height=\"%d\">\n", WIDTH, HEIGHT);
    
    double t = 0;
    
    while (t < 1000) {
        calculate_force(&sun, &earth);
        calculate_force(&sun, &moon);
        calculate_force(&earth, &moon);
        
        update_position(&sun);
        update_position(&earth);
        update_position(&moon);
        
        draw_body(&sun, fp);
        draw_body(&earth, fp);
        draw_body(&moon, fp);
        
        t += 0.01;
    }
    
    fprintf(fp, "</svg>");
    fclose(fp);
    
    return 0;
}