//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <GL/glut.h>

#define MAX_FIBONACCI 1000

int fibonacci[MAX_FIBONACCI];
int numFibonacci = 0;

void initFibonacci() {
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    numFibonacci = 2;
}

void generateFibonacci() {
    int i, j, temp;
    for (i = numFibonacci - 1, j = numFibonacci - 2; i < MAX_FIBONACCI; i++, j--) {
        temp = fibonacci[j] + fibonacci[j + 1];
        fibonacci[i] = temp;
    }
    numFibonacci++;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    glColor3f(0.0, 0.0, 1.0);
    int x = 50, y = 50;
    for (int i = 0; i < numFibonacci; i++) {
        glVertex2i(x, y);
        y -= 10;
    }
    glEnd();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27:
            exit(0);
        default:
            break;
    }
}

int main(int argc, char** argv) {
    srand(time(NULL));
    initFibonacci();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 400);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Fibonacci Sequence Visualizer");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}