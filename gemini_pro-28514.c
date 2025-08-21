//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

//Define the gravitational constant
#define G 6.67408e-11

//Define the mass of the Earth
#define M 5.972e24

//Define the radius of the Earth
#define R 6.371e6

//Define the time step
#define DT 1.0

//Define the number of particles
#define N 1000

//Define the particle structure
typedef struct {
  double x, y, z;  //Position
  double vx, vy, vz; //Velocity
  double m; //Mass
} Particle;

//Define the array of particles
Particle particles[N];

//Initialize the particles
void initParticles() {
  for (int i = 0; i < N; i++) {
    //Generate random positions within a sphere of radius R
    particles[i].x = (2.0 * R * ((double)rand() / (double)RAND_MAX)) - R;
    particles[i].y = (2.0 * R * ((double)rand() / (double)RAND_MAX)) - R;
    particles[i].z = (2.0 * R * ((double)rand() / (double)RAND_MAX)) - R;

    //Generate random velocities within a range of -100 to 100 m/s
    particles[i].vx = (200.0 * ((double)rand() / (double)RAND_MAX)) - 100.0;
    particles[i].vy = (200.0 * ((double)rand() / (double)RAND_MAX)) - 100.0;
    particles[i].vz = (200.0 * ((double)rand() / (double)RAND_MAX)) - 100.0;

    //Generate random masses within a range of 1 to 100 kg
    particles[i].m = (100.0 * ((double)rand() / (double)RAND_MAX)) + 1.0;
  }
}

//Calculate the gravitational force between two particles
void calcGravForce(Particle *p1, Particle *p2) {
  //Calculate the distance between the particles
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  //Calculate the gravitational force
  double f = (G * p1->m * p2->m) / (r * r);

  //Calculate the unit vector pointing from p1 to p2
  double ux = dx / r;
  double uy = dy / r;
  double uz = dz / r;

  //Apply the force to p1
  p1->vx += f * ux * DT;
  p1->vy += f * uy * DT;
  p1->vz += f * uz * DT;

  //Apply the force to p2
  p2->vx -= f * ux * DT;
  p2->vy -= f * uy * DT;
  p2->vz -= f * uz * DT;
}

//Update the positions and velocities of the particles
void updateParticles() {
  //Calculate the gravitational force between each pair of particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calcGravForce(&particles[i], &particles[j]);
    }
  }

  //Update the positions and velocities of the particles
  for (int i = 0; i < N; i++) {
    //Update the positions
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;

    //Update the velocities
    particles[i].vx += particles[i].vx * DT;
    particles[i].vy += particles[i].vy * DT;
    particles[i].vz += particles[i].vz * DT;
  }
}

//Draw the particles
void drawParticles() {
  //Set the point size
  glPointSize(2.0);

  //Draw the particles
  glBegin(GL_POINTS);
  for (int i = 0; i < N; i++) {
    glColor3f(1.0, 1.0, 1.0);
    glVertex3f(particles[i].x, particles[i].y, particles[i].z);
  }
  glEnd();
}

//Display the scene
void display() {
  //Clear the screen
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  //Draw the particles
  drawParticles();

  //Swap the buffers
  glutSwapBuffers();
}

//Reshape the window
void reshape(int w, int h) {
  //Set the viewport
  glViewport(0, 0, w, h);

  //Set the projection matrix
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(60.0, (double)w / (double)h, 1.0, 1000.0);

  //Set the modelview matrix
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  gluLookAt(0.0, 0.0, 100.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

//Idle function
void idle() {
  //Update the particles
  updateParticles();

  //Redisplay the scene
  glutPostRedisplay();
}

//Main function
int main(int argc, char **argv) {
  //Initialize GLUT
  glutInit(&argc, argv);

  //Create a window
  glutCreateWindow("Particle Simulation");

  //Set the display function
  glutDisplayFunc(display);

  //Set the reshape function
  glutReshapeFunc(reshape);

  //Set the idle function
  glutIdleFunc(idle);

  //Initialize the particles
  initParticles();

  //Enter the main loop
  glutMainLoop();

  return 0;
}