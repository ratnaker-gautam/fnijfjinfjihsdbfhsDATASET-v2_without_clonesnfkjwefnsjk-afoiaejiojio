//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

#define WIDTH 800
#define HEIGHT 600
#define PI 3.14159265358979323846

GLfloat theta = 0.0;
GLfloat theta_increment = 0.01;
GLfloat radius = 0.0;
GLfloat radius_increment = 0.1;
GLfloat x, y;
GLfloat x_increment, y_increment;
int iterations = 0;
int max_iterations = 100;

void display() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < iterations; i++) {
        x = radius * cos(theta);
        y = radius * sin(theta);
        glVertex2f(x, y);
        theta += theta_increment;
        radius += radius_increment;
        x_increment = (x * cos(theta) - y * sin(theta)) / cos(theta);
        y_increment = (x * sin(theta) + y * cos(theta)) / sin(theta);
        x += x_increment;
        y += y_increment;
    }
    glEnd();
    glFlush();
    iterations++;
    if (iterations >= max_iterations) {
        iterations = 0;
        max_iterations += 10;
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27:
            exit(0);
        default:
            break;
    }
}

void init() {
    glMatrixMode(GL_PROJECTION);
    gluPerspective(60.0, (GLfloat)WIDTH / (GLfloat)HEIGHT, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0, 0.0, -10.0);
    glRotatef(-90, 1.0, 0.0, 0.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Fibonacci Sequence Visualizer");
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    init();
    glutMainLoop();
    return 0;
}