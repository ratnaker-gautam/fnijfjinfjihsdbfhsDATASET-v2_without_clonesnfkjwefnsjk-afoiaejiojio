//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <GL/glu.h>

int windowWidth = 800;
int windowHeight = 600;

void drawSierpinskiTriangle(GLdouble x1, GLdouble y1, GLdouble x2, GLdouble y2, GLdouble x3, GLdouble y3, int depth) {
    if (depth == 0) {
        glBegin(GL_POLYGON);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
        glEnd();
    } else {
        GLdouble midX1 = (x1 + x2) / 2;
        GLdouble midY1 = (y1 + y2) / 2;
        GLdouble midX2 = (x2 + x3) / 2;
        GLdouble midY2 = (y2 + y3) / 2;
        GLdouble midX3 = (x1 + x3) / 2;
        GLdouble midY3 = (y1 + y3) / 2;

        drawSierpinskiTriangle(x1, y1, midX1, midY1, midX3, midY3, depth - 1);
        drawSierpinskiTriangle(midX1, midY1, x2, y2, midX2, midY2, depth - 1);
        drawSierpinskiTriangle(midX3, midY3, midX2, midY2, x3, y3, depth - 1);
    }
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    gluOrtho2D(0.0, windowWidth, 0.0, windowHeight);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    drawSierpinskiTriangle(0.0, 0.0, windowWidth, 0.0, windowWidth, windowHeight, 5);
    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Sierpinski Triangle");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}