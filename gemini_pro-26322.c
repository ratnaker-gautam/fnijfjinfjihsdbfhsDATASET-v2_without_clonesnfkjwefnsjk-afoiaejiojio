//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

// Physical constants
#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define M_E 5.972e24 // Earth's mass (kg)
#define R_E 6.371e6 // Earth's radius (m)

// Simulation parameters
#define DT 0.01 // Time step (s)
#define NUM_BODIES 10 // Number of bodies in the simulation

// Body structure
typedef struct {
    double mass; // Mass (kg)
    double x; // x-position (m)
    double y; // y-position (m)
    double vx; // x-velocity (m/s)
    double vy; // y-velocity (m/s)
} Body;

// Array of bodies
Body bodies[NUM_BODIES];

// Initialize the simulation
void init() {
    // Set the initial positions and velocities of the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = rand() % 1000000 + 1; // Random mass
        bodies[i].x = rand() % 1000000 - 500000; // Random x-position
        bodies[i].y = rand() % 1000000 - 500000; // Random y-position
        bodies[i].vx = rand() % 100 - 50; // Random x-velocity
        bodies[i].vy = rand() % 100 - 50; // Random y-velocity
    }
}

// Update the simulation
void update() {
    // Calculate the gravitational force between each pair of bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = i + 1; j < NUM_BODIES; j++) {
            // Calculate the distance between the bodies
            double dx = bodies[i].x - bodies[j].x;
            double dy = bodies[i].y - bodies[j].y;
            double dist = sqrt(dx * dx + dy * dy);

            // Calculate the gravitational force between the bodies
            double force = G * bodies[i].mass * bodies[j].mass / (dist * dist);

            // Calculate the acceleration of each body due to the gravitational force
            double ax = force * dx / dist;
            double ay = force * dy / dist;

            // Update the velocities of each body
            bodies[i].vx -= ax * DT;
            bodies[i].vy -= ay * DT;
            bodies[j].vx += ax * DT;
            bodies[j].vy += ay * DT;
        }
    }

    // Update the positions of the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
    }
}

// Draw the simulation
void display() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw each body
    for (int i = 0; i < NUM_BODIES; i++) {
        // Calculate the screen coordinates of the body
        int x = (int)(bodies[i].x / R_E * 500 + 500);
        int y = (int)(bodies[i].y / R_E * 500 + 500);

        // Draw the body
        glColor3f(1.0, 1.0, 1.0);
        glPointSize(2.0);
        glBegin(GL_POINTS);
        glVertex2i(x, y);
        glEnd();
    }

    // Flush the drawing commands
    glFlush();
}

// Handle keyboard input
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'q':
            exit(0);
    }
}

// Main function
int main(int argc, char** argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000, 1000);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("N-Body Simulation");

    // Set the display function
    glutDisplayFunc(display);

    // Set the idle function
    glutIdleFunc(update);

    // Set the keyboard function
    glutKeyboardFunc(keyboard);

    // Initialize the simulation
    init();

    // Start the GLUT event loop
    glutMainLoop();

    return 0;
}