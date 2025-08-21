//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <GL/glu.h>
#include <GL/gl.h>

#define PI 3.14159265358979323846
#define G 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY

GLUquadricObj *qobj;
GLfloat light_ambient[] = { 0.5, 0.5, 0.5, 0.0 };
GLfloat light_diffuse[] = { 1.0, 1.0, 1.0, 0.0 };
GLfloat light_position[] = { 0.0, 0.0, 1.0, 0.0 };

void init(void)
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    gluPerspective(45, 1.0, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(0, 0, -50);
    glutSolidSphere(10, 20, 20);
    glPopMatrix();
    glutSwapBuffers();
}

void timer(int value)
{
    static GLfloat angle = 0;
    angle += 1;
    glRotatef(angle, 0, 1, 0);
    glutPostRedisplay();
    glutTimerFunc(17, timer, 0);
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key) {
        case 27:
            exit(0);
        default:
            break;
    }
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Solar System Simulation");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(17, timer, 0);
    glutMainLoop();
    return 0;
}