//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<GL/glut.h>

//Initializing the Solar System
void init()
{
    glClearColor(0.0,0.0,0.0,0.0);
    gluPerspective(45,(double)800/600,0.1,100.0);
    gluLookAt(0.0,0.0,50.0,0.0,0.0,0.0,0.0,1.0,0.0);
}

//Drawing the Solar System
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glRotatef(30.0,1.0,0.0,0.0);
    glutSolidSphere(1.0,20,20);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(5.0,0.0,0.0);
    glutSolidSphere(0.5,20,20);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-5.0,0.0,0.0);
    glutSolidSphere(0.2,20,20);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0,5.0,0.0);
    glutSolidSphere(0.1,20,20);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0,-5.0,0.0);
    glutSolidSphere(0.1,20,20);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0,0.0,5.0);
    glutSolidSphere(0.1,20,20);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0,0.0,-5.0);
    glutSolidSphere(0.1,20,20);
    glPopMatrix();
    glutSwapBuffers();
}

//Main Function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800,600);
    glutCreateWindow("Solar System Simulation");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}