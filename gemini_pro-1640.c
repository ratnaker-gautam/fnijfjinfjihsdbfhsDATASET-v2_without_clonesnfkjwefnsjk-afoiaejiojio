//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    double x;
    double y;
} Vec2;

typedef struct {
    double mass;
    Vec2 pos;
    Vec2 vel;
    Vec2 acc;
} Body;

void init_body(Body *body, double mass, double x, double y) {
    body->mass = mass;
    body->pos.x = x;
    body->pos.y = y;
    body->vel.x = 0;
    body->vel.y = 0;
    body->acc.x = 0;
    body->acc.y = 0;
}

void update_body(Body *body, double dt) {
    // Update velocity
    body->vel.x += body->acc.x * dt;
    body->vel.y += body->acc.y * dt;
    
    // Update position
    body->pos.x += body->vel.x * dt;
    body->pos.y += body->vel.y * dt;
}

void calculate_acceleration(Body *body1, Body *body2) {
    // Calculate the distance between the two bodies
    double dx = body2->pos.x - body1->pos.x;
    double dy = body2->pos.y - body1->pos.y;
    double r = sqrt(dx * dx + dy * dy);
    
    // Calculate the force between the two bodies
    double f = (6.674e-11 * body1->mass * body2->mass) / (r * r);
    
    // Calculate the acceleration on body1 due to body2
    body1->acc.x += f * dx / r;
    body1->acc.y += f * dy / r;
    
    // Calculate the acceleration on body2 due to body1
    body2->acc.x -= f * dx / r;
    body2->acc.y -= f * dy / r;
}

int main() {
    // Initialize the bodies
    Body body1;
    init_body(&body1, 1e24, 0, 0);
    
    Body body2;
    init_body(&body2, 1e24, 1e11, 0);
    
    // Run the simulation
    double dt = 1e3;
    for (int i = 0; i < 1e6; i++) {
        // Calculate the acceleration on each body due to the other body
        calculate_acceleration(&body1, &body2);
        
        // Update the velocity and position of each body
        update_body(&body1, dt);
        update_body(&body2, dt);
        
        // Print the positions of the bodies
        printf("%f %f %f %f\n", body1.pos.x, body1.pos.y, body2.pos.x, body2.pos.y);
    }
    
    return 0;
}