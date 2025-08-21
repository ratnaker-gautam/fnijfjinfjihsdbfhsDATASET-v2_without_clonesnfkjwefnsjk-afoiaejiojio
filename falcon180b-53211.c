//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <GL/glut.h>

// Initializing the variables
int x = 0, y = 0, z = 0;
int move = 0;

// Function prototypes
void drawRobot();
void moveRobot();
void specialKey(int key, int x, int y);

// Initializing the GLUT
void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    gluPerspective(45, 1, 0.1, 50);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Drawing the robot
void drawRobot()
{
    glBegin(GL_LINES);
    glColor3f(1.0, 1.0, 1.0);
    glVertex3f(x, y, z);
    glVertex3f(x + 10, y, z);
    glEnd();
}

// Moving the robot
void moveRobot()
{
    if (move == 1)
    {
        x += 0.1;
        y += 0.1;
        z += 0.1;
    }
    else if (move == 2)
    {
        x -= 0.1;
        y -= 0.1;
        z -= 0.1;
    }
    else if (move == 3)
    {
        x += 0.1;
        y -= 0.1;
        z -= 0.1;
    }
    else if (move == 4)
    {
        x -= 0.1;
        y += 0.1;
        z -= 0.1;
    }
}

// Special key function
void specialKey(int key, int x, int y)
{
    if (key == GLUT_KEY_UP)
    {
        move = 1;
    }
    else if (key == GLUT_KEY_DOWN)
    {
        move = 2;
    }
    else if (key == GLUT_KEY_LEFT)
    {
        move = 3;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        move = 4;
    }
}

// Main function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Robot Movement Control");
    init();
    glutDisplayFunc(drawRobot);
    glutKeyboardFunc(specialKey);
    glutMainLoop();
    return 0;
}