//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <GL/glut.h>

#define WIDTH 800
#define HEIGHT 600

// Julia set parameters
double Cx = -0.7, Cy = 0.27015;

// Color palette
unsigned int colors[256];

// Initialize the color palette
void initColors() {
    for (int i = 0; i < 256; i++) {
        colors[i] = (i << 16) | ((i << 8) & 0x00FF00) | i;
    }
}

// Calculate the Julia set value for a given complex number
double julia(double complex z) {
    double complex c = Cx + Cy * I;
    for (int i = 0; i < 256; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            return i;
        }
    }
    return 0.0;
}

// Draw the Julia set
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = 1.5 * (x - WIDTH / 2.0) / (0.5 * WIDTH);
            double imag = 1.0 * (y - HEIGHT / 2.0) / (0.5 * HEIGHT);
            double complex z = real + imag * I;
            double value = julia(z);
            glColor3ub(colors[(int) value] >> 16, (colors[(int) value] >> 8) & 0xFF, colors[(int) value] & 0xFF);
            glBegin(GL_POINTS);
                glVertex2i(x, y);
            glEnd();
        }
    }
    glFlush();
}

// Handle window resizing
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.5, 1.5, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

// Main function
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Julia Set");
    initColors();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}