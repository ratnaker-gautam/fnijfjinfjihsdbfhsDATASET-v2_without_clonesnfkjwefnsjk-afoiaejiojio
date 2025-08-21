//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <GL/glu.h>

void drawFractal(int x1, int y1, int x2, int y2, int depth) {
    if (depth == 0) {
        glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x1, y2);
        glVertex2i(x2, y2);
        glVertex2i(x2, y1);
        glEnd();
    } else {
        int midX = (x1 + x2) / 2;
        int midY = (y1 + y2) / 2;
        int newDepth = depth - 1;
        drawFractal(x1, midY, midX, y2, newDepth);
        drawFractal(midX, y1, x2, midY, newDepth);
        drawFractal(midX, midY, midX, y2, newDepth);
        drawFractal(midX, midY, x2, y2, newDepth);
    }
}

void fractal(int x1, int y1, int x2, int y2, int depth) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= depth; i++) {
        double t = (double)i / depth;
        int x = x1 + (int)(t * (x2 - x1));
        int y = y1 + (int)(t * (y2 - y1));
        glVertex2i(x, y);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    fractal(0, 0, 800, 600, 5);
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Fractal");
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}