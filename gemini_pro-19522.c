//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: dynamic
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <GL/glut.h>

#define N 100
#define G 0.01
#define DT 0.01
#define MAX_AGE 300

typedef struct {
  double x, y, z;
  double vx, vy, vz;
  double m;
  int color;
} Planet;

Planet planets[N];
int n = 0;

static void init_planet(Planet *p) {
  p->x = rand() % 100;
  p->y = rand() % 100;
  p->z = rand() % 100;
  p->vx = (rand() % 100) - 50;
  p->vy = (rand() % 100) - 50;
  p->vz = (rand() % 100) - 50;
  p->m = 1 + rand() % 100;
  p->color = rand() % 10;
}

static void init_planets() {
  for (int i = 0; i < N; i++) {
    init_planet(&planets[i]);
  }
}

static void draw_planet(Planet *p) {
  glColor3f(1.0, 1.0, 1.0);
  glPointSize(1.0);
  glBegin(GL_POINTS);
  glVertex3d(p->x, p->y, p->z);
  glEnd();
}

static void draw_planets() {
  glPushMatrix();
  glRotatef(30.0, 1.0, 0.0, 0.0);
  glRotatef(30.0, 0.0, 1.0, 0.0);
  for (int i = 0; i < n; i++) {
    draw_planet(&planets[i]);
  }
  glPopMatrix();
}

static void update_planet(Planet *p) {
  // Update the velocity of the planet.
  for (int i = 0; i < n; i++) {
    if (i != p - planets) {
      double dx = planets[i].x - p->x;
      double dy = planets[i].y - p->y;
      double dz = planets[i].z - p->z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double a = G * planets[i].m / (r * r * r);
      p->vx += a * dx * DT;
      p->vy += a * dy * DT;
      p->vz += a * dz * DT;
    }
  }

  // Update the position of the planet.
  p->x += p->vx * DT;
  p->y += p->vy * DT;
  p->z += p->vz * DT;
}

static void update_planets() {
  for (int i = 0; i < n; i++) {
    update_planet(&planets[i]);
  }
}

static void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  draw_planets();
  glutSwapBuffers();
}

static void idle() {
  update_planets();
  glutPostRedisplay();
}

int main(int argc, char *argv[]) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(400, 400);
  glutCreateWindow("Planet Gravity Simulation");
  glutDisplayFunc(display);
  glutIdleFunc(idle);
  glClearColor(0.0, 0.0, 0.0, 1.0);
  glEnable(GL_DEPTH_TEST);
  init_planets();
  glutMainLoop();
  return 0;
}