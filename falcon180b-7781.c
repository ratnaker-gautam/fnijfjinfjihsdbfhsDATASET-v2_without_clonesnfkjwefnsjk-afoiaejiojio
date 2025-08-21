//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <GL/glut.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    gluOrtho2D(X_MIN, X_MAX, Y_MIN, Y_MAX);
}

void draw()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            double x = X_MIN + i * (X_MAX - X_MIN) / WIDTH;
            double y = Y_MIN + j * (Y_MAX - Y_MIN) / HEIGHT;
            int iter = mandelbrot(x, y);
            if (iter == MAX_ITER)
            {
                glColor3f(0.0, 0.0, 0.0);
            }
            else
            {
                glColor3f(iter / (float)MAX_ITER, iter / (float)MAX_ITER, iter / (float)MAX_ITER);
            }
            glVertex2d(x, y);
        }
    }
    glEnd();
    glutSwapBuffers();
}

int mandelbrot(double x, double y)
{
    double real = 0.0, imag = 0.0;
    int iter = 0;
    while (iter < MAX_ITER && real * real + imag * imag < 4.0)
    {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iter++;
    }
    return iter;
}

int main(int argc, char **argv)
{
    srand(time(NULL));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_SINGLE);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Mandelbrot Set");
    init();
    glutDisplayFunc(draw);
    glutMainLoop();
    return 0;
}