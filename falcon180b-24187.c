//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define variables
double x, y, z, vx, vy, vz, ax, ay, az, jx, jy, jz;
double m, q, r, F, G;

// Define functions
void init() {
    // Initialize variables
    x = 0;
    y = 0;
    z = 0;
    vx = 0;
    vy = 0;
    vz = 0;
    ax = 0;
    ay = 0;
    az = 0;
    jx = 0;
    jy = 0;
    jz = 0;
    m = 1;
    q = 1;
    r = 1;
    F = 0;
    G = 0;
}

void update() {
    // Update variables
    ax = ay = az = 0;
    jx = q * (vy - vx * y / r) / r / r;
    jy = -jx * x / r - q * z / r / r;
    jz = q * (vx - vy * x / r) / r / r;
    ax = jx / m;
    ay = jy / m;
    az = jz / m;
    vx += ax;
    vy += ay;
    vz += az;
    x += vx;
    y += vy;
    z += vz;
}

void display() {
    // Display variables
    printf("x = %.4f\ny = %.4f\nz = %.4f\n", x, y, z);
    printf("vx = %.4f\nvy = %.4f\nvz = %.4f\n", vx, vy, vz);
    printf("ax = %.4f\nay = %.4f\naz = %.4f\n", ax, ay, az);
    printf("jx = %.4f\n", jx);
    printf("jy = %.4f\n", jy);
    printf("jz = %.4f\n", jz);
}

void main() {
    srand(time(NULL));
    init();
    while (1) {
        update();
        display();
        printf("\nPress enter to continue...");
        getchar();
    }
    return 0;
}