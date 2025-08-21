//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <GL/glut.h>

// Define the fractal parameters
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 256

// Declare the fractal data
double complex c;
double complex z;
int iterations[WIDTH][HEIGHT];

// Generate the fractal
void generateFractal() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      // Map the pixel coordinates to the complex plane
      c = -2.0 + 4.0 * x / WIDTH + 4.0i * y / HEIGHT;
      z = 0.0;

      // Iterate the complex function
      for (int i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;

        // Check if the point has escaped the Mandelbrot set
        if (cabs(z) > 2.0) {
          iterations[x][y] = i;
          break;
        }
      }
    }
  }
}

// Draw the fractal
void drawFractal() {
  glBegin(GL_POINTS);
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      // Map the iterations to colors
      double color = iterations[x][y] / (double)MAX_ITERATIONS;
      glColor3f(color, color, color);

      // Draw the point
      glVertex2i(x, y);
    }
  }
  glEnd();
}

// Initialize the GLUT window
void initGLUT(int argc, char** argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(WIDTH, HEIGHT);
  glutCreateWindow("Mandelbrot Fractal");
}

// Display the fractal
void display() {
  glClear(GL_COLOR_BUFFER_BIT);
  drawFractal();
  glFlush();
}

// Main function
int main(int argc, char** argv) {
  // Initialize GLUT
  initGLUT(argc, argv);

  // Set the display function
  glutDisplayFunc(display);

  // Generate the fractal
  generateFractal();

  // Start the GLUT event loop
  glutMainLoop();

  return 0;
}