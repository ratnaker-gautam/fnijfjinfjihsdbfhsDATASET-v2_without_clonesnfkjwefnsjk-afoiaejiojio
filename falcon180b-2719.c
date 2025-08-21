//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <GL/glu.h>
#include <GL/gl.h>

#define PI 3.14159265358979323846

int width, height;
int win_id;

void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    gluOrtho2D(0.0, width, 0.0, height);
}

void drawCircle(double x, double y, double r) {
    int numPoints = 100;
    double angle = 2.0 * PI / numPoints;
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= numPoints; i++) {
        double theta = i * angle;
        double x1 = x + r * cos(theta);
        double y1 = y + r * sin(theta);
        glVertex2d(x1, y1);
    }
    glEnd();
}

void drawPlanet(double x, double y, double r) {
    glPushMatrix();
    glTranslatef(x, y, 0.0);
    glutSolidSphere(r, 20, 20);
    glPopMatrix();
}

void drawSun(double x, double y, double r) {
    glPushMatrix();
    glTranslatef(x, y, 0.0);
    glutSolidSphere(r, 20, 20);
    glPopMatrix();
}

void drawMoon(double x, double y, double r) {
    glPushMatrix();
    glTranslatef(x, y, 0.0);
    glutSolidSphere(r, 20, 20);
    glPopMatrix();
}

void drawSatellite(double x, double y, double r) {
    glPushMatrix();
    glTranslatef(x, y, 0.0);
    glutSolidSphere(r, 20, 20);
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawCircle(0, 0, 100);
    drawSun(200, 200, 50);
    drawMoon(300, 100, 10);
    drawSatellite(350, 150, 5);

    glFlush();
}

void main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Solar System Simulation");

    init();
    display();

    glutMainLoop();
}