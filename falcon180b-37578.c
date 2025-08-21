//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between min and max
double rand_double(double min, double max) {
    double rand_num = (double)rand() / RAND_MAX;
    return min + rand_num * (max - min);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    // Create a 3D vector
    double x = rand_double(-10, 10);
    double y = rand_double(-10, 10);
    double z = rand_double(-10, 10);

    // Calculate the magnitude of the vector
    double magnitude = sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));

    // Normalize the vector
    x /= magnitude;
    y /= magnitude;
    z /= magnitude;

    // Calculate the dot product of the vector and itself
    double dot_product = x * x + y * y + z * z;

    // Calculate the cross product of the vector and itself
    double cross_product_x = y * z - x * z;
    double cross_product_y = x * z - y * z;
    double cross_product_z = x * y - y * x;

    // Calculate the angle between the vector and the x-axis in radians
    double angle_rad = atan2(sqrt(pow(y, 2) + pow(z, 2)), x);

    // Convert the angle to degrees
    double angle_deg = angle_rad * (180 / M_PI);

    // Print the results
    printf("Vector: (%lf, %lf, %lf)\n", x, y, z);
    printf("Magnitude: %lf\n", magnitude);
    printf("Normalized Vector: (%lf, %lf, %lf)\n", x, y, z);
    printf("Dot Product: %lf\n", dot_product);
    printf("Cross Product: (%lf, %lf, %lf)\n", cross_product_x, cross_product_y, cross_product_z);
    printf("Angle with X-axis (in degrees): %lf\n", angle_deg);

    return 0;
}