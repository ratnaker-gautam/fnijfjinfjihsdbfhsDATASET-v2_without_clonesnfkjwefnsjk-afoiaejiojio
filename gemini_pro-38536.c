//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void update_particle(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

double distance(Particle *p1, Particle *p2) {
    return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
}

void collide(Particle *p1, Particle *p2) {
    double dx = p1->x - p2->x;
    double dy = p1->y - p2->y;
    double dv = p1->vx * dx + p1->vy * dy;
    
    double m1 = p1->mass;
    double m2 = p2->mass;
    
    double v1x = (m2 * p2->vx + m1 * (p1->vx - dv * dx / distance(p1, p2))) / (m1 + m2);
    double v2x = (m1 * p1->vx + m2 * (p2->vx - dv * dx / distance(p1, p2))) / (m1 + m2);
    double v1y = (m2 * p2->vy + m1 * (p1->vy - dv * dy / distance(p1, p2))) / (m1 + m2);
    double v2y = (m1 * p1->vy + m2 * (p2->vy - dv * dy / distance(p1, p2))) / (m1 + m2);
    
    p1->vx = v1x;
    p1->vy = v1y;
    p2->vx = v2x;
    p2->vy = v2y;
}

int main() {
    const double dt = 0.01;
    
    const int num_particles = 10;
    Particle particles[num_particles];
    
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].x = (double)rand() / RAND_MAX * 100.0;
        particles[i].y = (double)rand() / RAND_MAX * 100.0;
        particles[i].vx = (double)rand() / RAND_MAX * 10.0;
        particles[i].vy = (double)rand() / RAND_MAX * 10.0;
    }
    
    while (1) {
        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i], dt);
            
            for (int j = i + 1; j < num_particles; j++) {
                if (distance(&particles[i], &particles[j]) < 2.0) {
                    collide(&particles[i], &particles[j]);
                }
            }
        }
        
        // Draw the particles
        printf("\n");
        for (int i = 0; i < num_particles; i++) {
            printf("o ");
        }
        printf("\n");
    }
    
    return 0;
}