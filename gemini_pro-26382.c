//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#include <GL/glut.h>

// Create a new window
void createWindow() {
  glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
  glutInitWindowSize(800, 600);
  glutCreateWindow("My Browser Plugin");
}

// Called when the window is resized
void reshape(int width, int height) {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(45.0, (float)width / (float)height, 1.0, 100.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

// Called when the window is redrawn
void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glPushMatrix();
  // Draw a cube
  glBegin(GL_QUADS);
  glVertex3f(-1.0f, -1.0f, -1.0f);
  glVertex3f(-1.0f, 1.0f, -1.0f);
  glVertex3f(1.0f, 1.0f, -1.0f);
  glVertex3f(1.0f, -1.0f, -1.0f);
  glEnd();
  glPopMatrix();
  glutSwapBuffers();
}

// Called when a key is pressed
void keyboard(unsigned char key, int x, int y) {
  if (key == 27) {
    exit(0);
  }
}

// Main loop
int main(int argc, char** argv) {
  glutInit(&argc, argv);
  createWindow();
  glutReshapeFunc(reshape);
  glutDisplayFunc(display);
  glutKeyboardFunc(keyboard);
  glutMainLoop();
  return 0;
}