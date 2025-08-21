//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    double radius;
} Particle;

Particle particles[100];
int num_particles = 0;

void add_particle(double x, double y, double vx, double vy, double mass, double radius) {
    particles[num_particles].x = x;
    particles[num_particles].y = y;
    particles[num_particles].vx = vx;
    particles[num_particles].vy = vy;
    particles[num_particles].mass = mass;
    particles[num_particles].radius = radius;
    num_particles++;
}

void update_particles(double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        
        // Handle collisions with walls
        if (particles[i].x < 0 || particles[i].x > WIDTH) {
            particles[i].vx *= -1;
        }
        if (particles[i].y < 0 || particles[i].y > HEIGHT) {
            particles[i].vy *= -1;
        }
        
        for (int j = i + 1; j < num_particles; j++) {
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dist = sqrt(dx * dx + dy * dy);
            
            if (dist < particles[i].radius + particles[j].radius) {
                // Handle collision between particles
                double nx = dx / dist;
                double ny = dy / dist;
                
                double v1n = particles[i].vx * nx + particles[i].vy * ny;
                double v2n = particles[j].vx * nx + particles[j].vy * ny;
                
                double v1t = particles[i].vx * ny - particles[i].vy * nx;
                double v2t = particles[j].vx * ny - particles[j].vy * nx;
                
                double new_v1n = (v1n * (particles[i].mass - particles[j].mass) + v2n * 2.0 * particles[j].mass) / (particles[i].mass + particles[j].mass);
                double new_v2n = (v2n * (particles[j].mass - particles[i].mass) + v1n * 2.0 * particles[i].mass) / (particles[i].mass + particles[j].mass);
                
                double new_v1x = new_v1n * nx - v1t * ny;
                double new_v1y = new_v1n * ny + v1t * nx;
                
                double new_v2x = new_v2n * nx - v2t * ny;
                double new_v2y = new_v2n * ny + v2t * nx;
                
                particles[i].vx = new_v1x;
                particles[i].vy = new_v1y;
                particles[j].vx = new_v2x;
                particles[j].vy = new_v2y;
            }
        }
    }
}

void draw_particles() {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d at (%f, %f)\n", i, particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));
    
    // Add some particles
    for (int i = 0; i < 100; i++) {
        add_particle(rand() % WIDTH, rand() % HEIGHT, (rand() % 1000) / 100.0 - 5, (rand() % 1000) / 100.0 - 5, 1, 5);
    }
    
    // Update the particles
    for (int i = 0; i < 1000; i++) {
        update_particles(0.01);
    }
    
    // Draw the particles
    draw_particles();
    
    return 0;
}