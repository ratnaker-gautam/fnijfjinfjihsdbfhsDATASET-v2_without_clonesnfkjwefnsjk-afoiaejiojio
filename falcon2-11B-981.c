//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: cheerful
#include <GL/glut.h>

const int WIDTH = 800;
const int HEIGHT = 600;
const int BALL_RADIUS = 20;
const float GRAVITY = 0.5f;

GLfloat ball[2][2] = {
    { (float)WIDTH / 2.0f, (float)HEIGHT / 2.0f },
    { 0.0f, 0.0f }
};

void draw_ball()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
        glVertex2f(ball[0][0], ball[0][1]);
        glVertex2f(ball[0][0] + BALL_RADIUS, ball[0][1]);
        glVertex2f(ball[0][0] + BALL_RADIUS, ball[0][1] - BALL_RADIUS);
        glVertex2f(ball[0][0], ball[0][1] - BALL_RADIUS);
    glEnd();

    glFlush();
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Bouncing Ball");

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-WIDTH, WIDTH, -HEIGHT, HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(draw_ball);
    glutMainLoop();

    return 0;
}