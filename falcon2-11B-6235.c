//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>

#define PI 3.14159265

int width, height;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -10.0f);

    glColor3f(1.0f, 0.0f, 0.0f);
    glutWireCube(1.0f);

    glColor3f(0.0f, 1.0f, 0.0f);
    glutWireCube(1.0f);

    glColor3f(0.0f, 0.0f, 1.0f);
    glutWireCube(1.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    glutWireCube(1.0f);

    glFlush();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Pac-Man Game Clone");
    width = glutGet(GLUT_WINDOW_WIDTH);
    height = glutGet(GLUT_WINDOW_HEIGHT);
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, width, 0.0, height);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, "light_position.glVertex3fv");

    glLightfv(GL_LIGHT0, GL_DIFFUSE, "light_diffuse.glColor3fv");
    glLightfv(GL_LIGHT0, GL_SPECULAR, "light_specular.glColor3fv");

    glEnable(GL_LIGHT0);

    glShadeModel(GL_SMOOTH);

    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glutDisplayFunc(display);
    glutIdleFunc(display);
    glutMainLoop();
    return 0;
}