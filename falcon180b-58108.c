//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

#define PI 3.14159265358979323846

void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    gluPerspective(45, 1, 0.1, 100);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(0, 0, -5);
    glBegin(GL_LINES);
    glColor3f(0.5, 0.5, 0.5);
    glVertex3f(-10, 0, 0);
    glVertex3f(10, 0, 0);
    glColor3f(0.8, 0.8, 0.8);
    glVertex3f(-10, 0, 0);
    glVertex3f(-10, 0, 5);
    glColor3f(0.9, 0.9, 0.9);
    glVertex3f(10, 0, 0);
    glVertex3f(10, 0, 5);
    glColor3f(1.0, 1.0, 1.0);
    glVertex3f(-10, 0, 5);
    glVertex3f(10, 0, 5);
    glEnd();
    glPopMatrix();
    glFlush();
}

void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 'q':
            exit(0);
        default:
            break;
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Fibonacci Sequence Visualizer");
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    init();
    glutMainLoop();
    return 0;
}