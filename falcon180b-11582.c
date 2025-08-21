//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <GL/glut.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;
    while (iterations < MAX_ITERATIONS && (real*real + imag*imag) <= 4) {
        double tempReal = real*real - imag*imag + x;
        imag = 2*real*imag + y;
        real = tempReal;
        iterations++;
    }
    return iterations;
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            double color = (double)iterations / MAX_ITERATIONS;
            glColor3f(color, color, color);
            glBegin(GL_QUADS);
            glVertex2i(x, y);
            glVertex2i(x + 1, y);
            glVertex2i(x, y + 1);
            glVertex2i(x + 1, y + 1);
            glEnd();
        }
    }
    glutSwapBuffers();
}

int main(int argc, char** argv) {
    srand(time(NULL));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Mandelbrot Set");
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}