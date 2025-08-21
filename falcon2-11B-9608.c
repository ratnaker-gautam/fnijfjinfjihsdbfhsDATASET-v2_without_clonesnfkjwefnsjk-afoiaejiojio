//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

// Function to calculate the acceleration of a mass point
double accel(double x, double y, double dx, double dy, double m) {
    double forcex = 0.0;
    double forcey = 0.0;
    
    if(x > 0) {
        forcex = 0.1;
    } else if(x < 0) {
        forcex = -0.1;
    }
    
    if(y > 0) {
        forcey = 0.1;
    } else if(y < 0) {
        forcey = -0.1;
    }
    
    double accelx = forcex / m;
    double accely = forcey / m;
    
    return (accelx, accely);
}

// Function to calculate the velocity of a mass point
void vel(double x, double y, double dx, double dy, double m, double *velx, double *vely) {
    double a = accel(x, y, dx, dy, m);
    
    *velx = dx + a*dx*0.5;
    *vely = dy + a*dy*0.5;
}

// Function to calculate the position of a mass point
void pos(double x, double y, double dx, double dy, double m, double *xpos, double *ypos) {
    double vx = 0.0;
    double vy = 0.0;
    
    vel(x, y, dx, dy, m, &vx, &vy);
    
    *xpos = x + vx;
    *ypos = y + vy;
}

int main() {
    double x = 0.0;
    double y = 0.0;
    double dx = 0.0;
    double dy = 0.0;
    double m = 1.0;
    
    double velx, vely;
    double xpos, ypos;
    
    pos(x, y, dx, dy, m, &xpos, &ypos);
    
    printf("x = %f, y = %f\n", xpos, ypos);
    
    vel(x, y, dx, dy, m, &velx, &vely);
    
    printf("dx = %f, dy = %f\n", dx, dy);
    
    accel(x, y, dx, dy, m);
    
    return 0;
}