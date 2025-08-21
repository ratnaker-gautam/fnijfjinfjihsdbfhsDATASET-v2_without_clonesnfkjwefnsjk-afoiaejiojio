//Code Llama-13B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: excited
/*
 * Fibonacci Sequence Visualizer
 *
 * Generates a unique Fibonacci sequence and visualizes it on the screen.
 *
 * Uses a combination of C and OpenGL to create a dynamic and interactive visualization.
 */

#include <stdio.h>
#include <stdlib.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

/* Global variables */
GLfloat angle = 0.0;
GLfloat step = 10.0;
GLfloat color = 0.0;

/* Functions */
void drawFibonacci(int n) {
  if (n == 0) return;

  glColor3f(color, 0.0, 0.0);
  glBegin(GL_POLYGON);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.0, 1.0);
    glVertex2f(1.0, 1.0);
    glVertex2f(1.0, 0.0);
  glEnd();

  color += step;
  glPushMatrix();
    glTranslatef(0.5, 0.0, 0.0);
    drawFibonacci(n-1);
  glPopMatrix();

  glPushMatrix();
    glTranslatef(0.0, 0.5, 0.0);
    drawFibonacci(n-2);
  glPopMatrix();
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glRotatef(angle, 0.0, 0.0, 1.0);

  drawFibonacci(10);

  glutSwapBuffers();
}

void reshape(int w, int h) {
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
}

void idle() {
  angle += 0.5;
  glutPostRedisplay();
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(500, 500);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Fibonacci Sequence Visualizer");

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutIdleFunc(idle);

  glutMainLoop();

  return 0;
}