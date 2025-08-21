//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <GL/glu.h>

double angle = 0;
double angleVelocity = 0;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_LINES);
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(sin(angle) * 10, cos(angle) * 10, 0.0);
    glEnd();

    glFlush();
}

void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 'a':
        case 'A':
            angleVelocity = 0.1;
            break;
        case 'd':
        case 'D':
            angleVelocity = -0.1;
            break;
        default:
            break;
    }
}

void idle() {
    angle += angleVelocity;
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Drone");

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);

    glutMainLoop();

    return 0;
}