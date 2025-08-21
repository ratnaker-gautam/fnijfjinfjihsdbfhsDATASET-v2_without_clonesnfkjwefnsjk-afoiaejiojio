//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define MAX_DEPTH 100

float fractal_value(float x, float y, int iterations)
{
    float real = 0.0;
    float imaginary = 0.0;
    float magnitude = 0.0;
    int i;

    for (i = 0; i < iterations; i++)
    {
        float new_real = real * real - imaginary * imaginary + x;
        float new_imaginary = 2.0 * real * imaginary + y;
        real = new_real;
        imaginary = new_imaginary;
        magnitude += pow(real * real + imaginary * imaginary, 2.0);
    }

    return magnitude;
}

void render_scene(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

    int i, j;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            float x = (float)j / WIDTH * 3.0;
            float y = (float)i / HEIGHT * 2.0;
            float value = fractal_value(x, y, MAX_ITERATIONS);
            float color_value = value / MAX_DEPTH;

            glColor3f(color_value, color_value, color_value);
            glVertex2f(x, y);
        }
    }

    glEnd();
    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27:
            exit(0);
        default:
            break;
    }
}

void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Fractal Generator");

    glClearColor(0.0, 0.0, 0.0, 0.0);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(render_scene);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}