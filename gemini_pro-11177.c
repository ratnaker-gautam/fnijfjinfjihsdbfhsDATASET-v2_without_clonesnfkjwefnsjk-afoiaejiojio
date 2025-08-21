//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_PLANETS 100

// Planet structure
typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

// Thread data structure
typedef struct {
    Planet *planets;
    int start;
    int end;
} ThreadData;

// Gravitational constant
const double G = 6.674e-11;

// Function to calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2, double *fx, double *fy, double *fz) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    
    *fx = G * p1->mass * p2->mass * dx / (r * r * r);
    *fy = G * p1->mass * p2->mass * dy / (r * r * r);
    *fz = G * p1->mass * p2->mass * dz / (r * r * r);
}

// Function to calculate the acceleration of a planet
void calculate_acceleration(Planet *p, double fx, double fy, double fz) {
    p->vx += fx / p->mass;
    p->vy += fy / p->mass;
    p->vz += fz / p->mass;
}

// Function to update the position of a planet
void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

// Thread function to calculate the forces on a subset of planets
void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    
    for (int i = data->start; i < data->end; i++) {
        Planet *p1 = &data->planets[i];
        
        double fx = 0;
        double fy = 0;
        double fz = 0;
        
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;
            
            Planet *p2 = &data->planets[j];
            
            double fx_temp, fy_temp, fz_temp;
            calculate_force(p1, p2, &fx_temp, &fy_temp, &fz_temp);
            
            fx += fx_temp;
            fy += fy_temp;
            fz += fz_temp;
        }
        
        calculate_acceleration(p1, fx, fy, fz);
    }
    
    return NULL;
}

int main() {
    // Initialize planets
    Planet planets[NUM_PLANETS];
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24;
        planets[i].x = (double)rand() / RAND_MAX * 1e12;
        planets[i].y = (double)rand() / RAND_MAX * 1e12;
        planets[i].z = (double)rand() / RAND_MAX * 1e12;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }
    
    // Create threads
    pthread_t threads[4];
    ThreadData data[4];
    for (int i = 0; i < 4; i++) {
        data[i].planets = planets;
        data[i].start = i * NUM_PLANETS / 4;
        data[i].end = (i + 1) * NUM_PLANETS / 4;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }
    
    // Join threads
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Update planet positions
    double dt = 1e3;
    for (int i = 0; i < NUM_PLANETS; i++) {
        update_position(&planets[i], dt);
    }
    
    return 0;
}