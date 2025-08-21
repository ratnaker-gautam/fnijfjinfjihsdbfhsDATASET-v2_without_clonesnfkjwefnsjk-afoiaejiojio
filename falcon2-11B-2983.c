//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <math.h>

const double PI = 3.14159265358979323846;

struct Planet {
    double x, y, vx, vy;
    double mass;
};

double distance(struct Planet* p1, struct Planet* p2) {
    return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
}

void update_position(struct Planet* p, struct Planet* other) {
    double r = distance(p, other);
    double G = 6.67430e-11;
    double m1 = p->mass;
    double m2 = other->mass;

    double Fx = (m2 / r) * (p->x - other->x);
    double Fy = (m2 / r) * (p->y - other->y);

    double vx = p->vx + Fx / m1;
    double vy = p->vy + Fy / m1;

    p->x += vx;
    p->y += vy;
}

int main() {
    struct Planet earth = {0, 0, 0, 5.97219e24};
    struct Planet mars = {0, 0, 0, 6.39e23};

    while (1) {
        update_position(&earth, &mars);
        update_position(&mars, &earth);

        printf("Earth: (%f, %f)\n", earth.x, earth.y);
        printf("Mars: (%f, %f)\n", mars.x, mars.y);

        if (distance(&earth, &mars) < 1.0) {
            printf("Collision detected!\n");
            break;
        }

        double dt = 1.0; // time step

        earth.vx = earth.vx + earth.vy * dt / distance(&earth, &mars);
        earth.vy = earth.vy + earth.vx * dt / distance(&earth, &mars);

        mars.vx = mars.vx + mars.vy * dt / distance(&earth, &mars);
        mars.vy = mars.vy + mars.vx * dt / distance(&earth, &mars);
    }

    return 0;
}