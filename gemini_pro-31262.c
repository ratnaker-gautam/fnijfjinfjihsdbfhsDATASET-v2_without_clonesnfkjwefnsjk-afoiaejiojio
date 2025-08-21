//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

// Initial conditions
#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define MASS_EARTH 5.972e24 // Mass of the Earth (kg)
#define MASS_MOON 7.348e22 // Mass of the Moon (kg)
#define RADIUS_EARTH 6.371e6 // Radius of the Earth (m)
#define RADIUS_MOON 1.737e6 // Radius of the Moon (m)
#define DISTANCE_EARTH_MOON 3.844e8 // Distance between the Earth and the Moon (m)

// Simulation parameters
#define DT 1 // Time step (s)
#define NUM_STEPS 100000 // Number of time steps

// Data structures
typedef struct {
  double x, y, z; // Position (m)
  double vx, vy, vz; // Velocity (m/s)
  double m; // Mass (kg)
} Body;

// Function prototypes
void init();
void display();
void update();

// Global variables
Body earth, moon;

int main(int argc, char **argv) {
  // Initialize GLUT
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Two-Body Simulation");

  // Register callback functions
  glutDisplayFunc(display);
  glutIdleFunc(update);

  // Initialize the simulation
  init();

  // Start the main loop
  glutMainLoop();

  return 0;
}

void init() {
  // Set the initial conditions
  earth.x = 0.;
  earth.y = 0.;
  earth.z = 0.;
  earth.vx = 0.;
  earth.vy = 0.;
  earth.vz = 0.;
  earth.m = MASS_EARTH;

  moon.x = DISTANCE_EARTH_MOON;
  moon.y = 0.;
  moon.z = 0.;
  moon.vx = 0.;
  moon.vy = 200.;
  moon.vz = 0.;
  moon.m = MASS_MOON;
}

void display() {
  // Clear the screen
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the Earth
  glColor3f(0., 0., 1.);
  glPushMatrix();
  glTranslatef(earth.x / RADIUS_EARTH, earth.y / RADIUS_EARTH, earth.z / RADIUS_EARTH);
  glutSolidSphere(1., 50, 50);
  glPopMatrix();

  // Draw the Moon
  glColor3f(1., 1., 1.);
  glPushMatrix();
  glTranslatef(moon.x / RADIUS_MOON, moon.y / RADIUS_MOON, moon.z / RADIUS_MOON);
  glutSolidSphere(1., 50, 50);
  glPopMatrix();

  // Swap the front and back buffers
  glutSwapBuffers();
}

void update() {
  // Calculate the gravitational force between the Earth and the Moon
  double dx = moon.x - earth.x;
  double dy = moon.y - earth.y;
  double dz = moon.z - earth.z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  double f = G * earth.m * moon.m / (r * r);

  // Calculate the acceleration of the Earth and the Moon
  double ax = f * dx / r;
  double ay = f * dy / r;
  double az = f * dz / r;
  moon.vx += ax * DT;
  moon.vy += ay * DT;
  moon.vz += az * DT;

  // Update the positions of the Earth and the Moon
  earth.x += earth.vx * DT;
  earth.y += earth.vy * DT;
  earth.z += earth.vz * DT;
  moon.x += moon.vx * DT;
  moon.y += moon.vy * DT;
  moon.z += moon.vz * DT;

  // Redisplay the scene
  glutPostRedisplay();
}