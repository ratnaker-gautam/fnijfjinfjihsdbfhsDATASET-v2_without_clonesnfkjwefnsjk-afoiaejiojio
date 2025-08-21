//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <GL/glut.h>

// Define the mass, radius, and position of the ball
#define MASS 1.0
#define RADIUS 0.1
#define INITIAL_X_POS 0.0
#define INITIAL_Y_POS 0.0

// Define the initial velocity of the ball
#define INITIAL_X_VEL 1.0
#define INITIAL_Y_VEL 1.0

// Define the acceleration due to gravity
#define GRAVITY 9.81

// Define the time step
#define DT 0.01

// Define the size of the window
#define WIDTH 500
#define HEIGHT 500

// Declare the global variables
double x_pos = INITIAL_X_POS;
double y_pos = INITIAL_Y_POS;
double x_vel = INITIAL_X_VEL;
double y_vel = INITIAL_Y_VEL;

// Display the ball
void display() {
  // Clear the window
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the ball
  glColor3f(1.0, 0.0, 0.0);
  glBegin(GL_TRIANGLE_FAN);
  glVertex2f(x_pos, y_pos);
  for (double angle = 0; angle < 2 * M_PI; angle += M_PI / 100) {
    glVertex2f(x_pos + RADIUS * cos(angle), y_pos + RADIUS * sin(angle));
  }
  glEnd();

  // Swap the buffers
  glutSwapBuffers();
}

// Update the position of the ball
void update() {
  // Update the position of the ball
  x_pos += x_vel * DT;
  y_pos += y_vel * DT - 0.5 * GRAVITY * DT * DT;

  // Update the velocity of the ball
  y_vel -= GRAVITY * DT;

  // Check if the ball has hit the ground
  if (y_pos < RADIUS) {
    // Bounce the ball off the ground
    y_vel = -y_vel;
    y_pos = RADIUS;
  }

  // Check if the ball has hit the left or right wall
  if (x_pos < RADIUS || x_pos > WIDTH - RADIUS) {
    // Bounce the ball off the wall
    x_vel = -x_vel;
  }

  // Post the display callback
  glutPostRedisplay();
}

// Initialize the simulation
void init() {
  // Set the background color to white
  glClearColor(1.0, 1.0, 1.0, 1.0);

  // Set the orthographic projection
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, WIDTH, 0, HEIGHT, -1, 1);
}

// Main function
int main(int argc, char** argv) {
  // Initialize GLUT
  glutInit(&argc, argv);

  // Set the display mode
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

  // Set the window size
  glutInitWindowSize(WIDTH, HEIGHT);

  // Set the window position
  glutInitWindowPosition(100, 100);

  // Create the window
  glutCreateWindow("Physics Simulation");

  // Initialize the simulation
  init();

  // Set the display callback
  glutDisplayFunc(display);

  // Set the update callback
  glutIdleFunc(update);

  // Start the main loop
  glutMainLoop();

  return 0;
}