//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
	double x, y;
	double vx, vy;
	double m;
	char *name;
} body;

body bodies[] = {
	{0, 0, 0, 0, 1.989e30, "Sun"},
	{0.3871e12, 0, 0, 12.22e3, 5.972e24, "Earth"},
	{0.7234e12, 0, 0, 9.69e3, 6.417e23, "Mars"},
	{1.082e12, 0, 0, 6.17e3, 1.899e27, "Jupiter"},
	{1.514e12, 0, 0, 5.43e3, 5.685e26, "Saturn"},
	{2.871e12, 0, 0, 4.74e3, 8.683e25, "Uranus"},
	{4.495e12, 0, 0, 4.22e3, 1.024e26, "Neptune"},
};

int main() {
	int i, j;
	double dt = 1e3;
	double G = 6.674e-11;

	// Initialize velocities
	for (i = 1; i < 7; i++) {
		bodies[i].vx = sqrt(G * bodies[0].m / bodies[i].x);
		bodies[i].vy = 0;
	}

	// Simulation loop
	for (int t = 0; t < 1e6; t++) {
		// Calculate accelerations
		for (i = 1; i < 7; i++) {
			bodies[i].vx = 0;
			bodies[i].vy = 0;
			for (j = 0; j < 7; j++) {
				if (i == j) continue;
				double dx = bodies[i].x - bodies[j].x;
				double dy = bodies[i].y - bodies[j].y;
				double r = sqrt(dx * dx + dy * dy);
				double a = G * bodies[j].m / (r * r);
				bodies[i].vx += a * dx / r;
				bodies[i].vy += a * dy / r;
			}
		}

		// Update positions
		for (i = 1; i < 7; i++) {
			bodies[i].x += bodies[i].vx * dt;
			bodies[i].y += bodies[i].vy * dt;
		}

		// Output positions
		for (i = 1; i < 7; i++) {
			printf("%s: %.2e, %.2e\n", bodies[i].name, bodies[i].x, bodies[i].y);
		}
		printf("\n");
	}

	return 0;
}