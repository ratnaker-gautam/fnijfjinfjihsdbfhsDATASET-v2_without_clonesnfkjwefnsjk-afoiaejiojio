//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <GL/glut.h>

#define PI 3.14159265358979323846

// Solar System Constants
#define G 6.674e-11
#define DAY 86400.0

// Planetary Constants
#define AU 149597870.7
#define EARTH_MASS 5.972e24
#define EARTH_RADIUS 6371.0
#define EARTH_GRAVITY 9.81
#define EARTH_DAY 24.0*3600.0

// Initialize OpenGL
void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    gluPerspective(45.0, (GLfloat)800.0/(GLfloat)600.0, 0.1, 100.0);
}

// Display the Solar System
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    gluLookAt(0.0, 0.0, 50.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    glutWireSphere(EARTH_RADIUS, 20, 20);
    glutWireSphere(2*EARTH_RADIUS, 20, 20);
    glutWireSphere(4*EARTH_RADIUS, 20, 20);
    glutWireSphere(6*EARTH_RADIUS, 20, 20);
    glutWireSphere(8*EARTH_RADIUS, 20, 20);
    glutWireSphere(10*EARTH_RADIUS, 20, 20);
    glutWireSphere(12*EARTH_RADIUS, 20, 20);
    glutSwapBuffers();
}

// Main Program
int main(int argc, char **argv) {
    srand(time(NULL));
    init();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Solar System Simulation");
    glutDisplayFunc(display);
    glutIdleFunc(display);
    glutMainLoop();
    return 0;
}