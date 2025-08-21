//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: romantic
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<time.h>

// Define constants
#define PI 3.141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067982148086513282306647093844609550582231725359408128481
#define G 6.67428e-11
#define M 5.972e24
#define R 6371000
#define m 1.988e30

// Function prototypes
void simulate(double x1, double y1, double v1, double t);

// Global variables
double x[3];
double y[3];
double v[3];
double t[3];
int count;

int main()
{
    srand(time(0));

    printf("Welcome to the Romantic Gravity Simulation! \n");
    printf("Enter the initial positions and velocities of the objects: \n");

    // Read initial positions and velocities
    scanf("%lf %lf %lf %lf %lf %lf", &x[0], &y[0], &v[0], &x[1], &y[1], &v[1]);
    x[2] = x[0];
    y[2] = y[0];
    v[2] = v[0];

    // Simulate the movement of objects
    for (int i = 0; i < 100000; i++) {
        count++;
        simulate(x[0], y[0], v[0], t[0]);
        simulate(x[1], y[1], v[1], t[1]);
        simulate(x[2], y[2], v[2], t[2]);
        if (count % 1000 == 0) {
            printf("Simulation Step: %d \n", count);
        }
    }

    // Print the final positions of the objects
    printf("Final Positions: \n");
    printf("Object 1: (%lf, %lf) \n", x[0], y[0]);
    printf("Object 2: (%lf, %lf) \n", x[1], y[1]);
    printf("Object 3: (%lf, %lf) \n", x[2], y[2]);

    return 0;
}

// Function to simulate the movement of objects
void simulate(double x1, double y1, double v1, double t1)
{
    double x2, y2, v2, t2;

    // Calculate the positions and velocities of the objects
    x2 = x1 + v1 * t1;
    y2 = y1 + v1 * t1;
    v2 = v1;
    t2 = t1;

    // Check if the objects are colliding
    if (sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)) < R) {
        // Calculate the new positions and velocities of the objects
        x1 = x2 - 2 * x1 + x[2];
        y1 = y2 - 2 * y1 + y[2];
        v1 = (v2 - v[2]) / (2 * m);
        t1 = 0;
        v[2] = (v1 + v[2]) / 2;
        x[2] = x[2] + 2 * x1 - 2 * x[1];
        y[2] = y[2] + 2 * y1 - 2 * y[1];
        count++;
    } else {
        // Update the positions and velocities of the objects
        v1 = v1 + G * M * t1 / (pow(x2 - x1, 2) + pow(y2 - y1, 2));
        x1 = x2;
        y1 = y2;
        t1 = t1 + 1;
    }
}