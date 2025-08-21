//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WIDTH 800
#define HEIGHT 600
#define VIEW_ANGLE 45.0
#define ASPECT (WIDTH / HEIGHT)
#define NEAR 0.1
#define FAR 200.0
#define MAX_DEPTH 5

float rotation = 0.0;

void init(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClearDepth(1.0);
    glDepthFunc(GL_LEQUAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(VIEW_ANGLE, ASPECT, NEAR, FAR);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0, 0.0, -5.0);
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glRotatef(rotation, 0.0, 1.0, 0.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(1.0, 0.0, 0.0);
    for (int i = 0; i < MAX_DEPTH; i++) {
        float x = cos(rotation * i * 2.0 * PI / (float)MAX_DEPTH) * (float)i;
        float y = sin(rotation * i * 2.0 * PI / (float)MAX_DEPTH) * (float)i;
        glVertex3f(x, y, 0.0);
    }
    glEnd();
    glutSwapBuffers();
    rotation += 0.1;
    if (rotation > 2.0 * PI) {
        rotation = 0.0;
    }
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 27) {
        exit(0);
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Fibonacci Sequence Visualizer");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}