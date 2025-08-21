//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdlib.h>
#include <math.h>
#define sqr(x) ((x)*(x))
#define cube(x)  ((x)*(x)*(x))
#define radians(x)  ((x)*M_PI/180)
#define degrees(x)  ((x)*180/M_PI)
#define MaxPlanets  1000
#define BigPlanet   12
#define VelTol      0.001
#define dt          0.001

typedef struct {
    double mass;
    double radius;
    double omega;
    double tilt;
    double posx, posy, posz;
    double speedx, speedy, speedz;
    double MaxSpeed;
} Planet;

Planet planets[MaxPlanets];
int nPlanets = 0;
int nSteps = 0;

void Gravitation (Planet *p, Planet *q);
void Kepler_Eq(Planet *pl);

int main() {
  int i, j;

  Planet Sun = {
    1e27, 1e6, 0., radians(23.44),
    0., 0., 0., 0., 0.} ;
  planets[nPlanets++] = Sun;

  for (i=0; i<BigPlanet; i++) {
    Planet Mars = {
      6.42e23, 3.3972e6, radians(0.52401), radians(25.19),
      -3.5652e8, 5.6291e8, 2.6369e8, 0., 0.} ;
    planets[nPlanets++] = Mars;
  }

  Planet Earth = {
    5.972e24, 6.378137e6, radians(0.0041), radians(23.4392811),
    -1.47098e8, 1.44007e8, 2.6626e8,0., 0.} ;
  planets[nPlanets++] = Earth;

  for (nSteps=0; nSteps<=10000; nSteps++) {
    #pragma omp parallel for firstprivate(j)
    for (i=0; i<nPlanets; i++) {
      for (j=0; j<nPlanets; j++)
        if (i!=j) Gravitation(&planets[i],&planets[j]);
    }
    #pragma omp parallel for
    for (i=0; i<nPlanets; i++) {
      Planet *pl = &planets[i];
      pl->posx += pl->speedx * dt;
      pl->posy += pl->speedy * dt;
      pl->posz += pl->speedz * dt;
      Kepler_Eq(pl);
    }
  }
  exit(0);
}

void Gravitation (Planet *p, Planet *q) {
  double dx = p->posx - q->posx;
  double dy = p->posy - q->posy;
  double dz = p->posz - q->posz;
  double dr = sqrt(sqr(dx) + sqr(dy) + sqr(dz));
  double force = 6.674e-11 * p->mass * q->mass / (dr * dr * dr);
  p->speedx -= force * dx / p->mass * dt;
  p->speedy -= force * dy / p->mass * dt;
  p->speedz -= force * dz / p->mass * dt;
  q->speedx += force * dx / q->mass * dt;
  q->speedy += force * dy / q->mass * dt;
  q->speedz += force * dz / q->mass * dt;
}

void Kepler_Eq(Planet *pl) {
  pl->radius = sqrt(sqr(pl->posx) + sqr(pl->posy) + sqr(pl->posz));
  if (fabs(pl->speedx) < VelTol) pl->speedx = 0.;
  if (fabs(pl->speedy) < VelTol) pl->speedy = 0.;
  if (fabs(pl->speedz) < VelTol) pl->speedz = 0.;
  pl->omega = atan2(pl->speedy, pl->speedx);
  if (fabs(pl->omega) < 0.001)
    pl->omega = 0.;
  pl->tilt = atan2(pl->posz, sqrt(sqr(pl->posx) + sqr(pl->posy)));
  if (fabs(pl->tilt) < 0.001)
    pl->tilt = 0.;
}