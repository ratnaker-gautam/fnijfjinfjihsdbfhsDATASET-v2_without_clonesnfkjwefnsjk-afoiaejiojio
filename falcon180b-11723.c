//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <GL/glut.h>

#define PI 3.14159265358979323846

float xmin = -10, xmax = 10, ymin = -10, ymax = 10;
float xc = 0, yc = 0;
float r = 0.5, v = 0.01;

void init() {
    glClearColor(0, 0, 0, 0);
    gluOrtho2D(xmin, xmax, ymin, ymax);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    glColor3f(1, 0, 0);
    glVertex2f(xc, yc);
    glEnd();
    glFlush();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27:
            exit(0);
        case 'a':
            xc -= v;
            if (xc < xmin) xc = xmax;
            break;
        case 'd':
            xc += v;
            if (xc > xmax) xc = xmin;
            break;
        case 'w':
            yc -= v;
            if (yc < ymin) yc = ymax;
            break;
        case's':
            yc += v;
            if (yc > ymax) yc = ymin;
            break;
    }
    glutPostRedisplay();
}

void animate() {
    if (fabs(xc) < r) {
        v = -v;
    } else if (fabs(yc) < r) {
        v = -v;
    }
    xc += v * cos(2 * PI * rand() / RAND_MAX);
    yc += v * sin(2 * PI * rand() / RAND_MAX);
    glutPostRedisplay();
}

int main(int argc, char **argv) {
    srand(time(NULL));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bouncing Ball");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(animate);
    glutMainLoop();
    return 0;
}