//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* 
   This program computes the approximation of the value of Pi 
   using the Monte Carlo method, while also providing insight 
   into the principles of probability and geometry. 
*/

#define TOTAL_POINTS 1000000

// Function to generate random points and estimate Pi
double estimate_pi(int total_points) {
    int inside_circle = 0;

    for (int i = 0; i < total_points; i++) {
        // Generate random x and y coordinates in the range [0, 1]
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;

        // Calculate the distance from the origin
        if (x * x + y * y <= 1.0) {
            inside_circle++; // The point is inside the circle
        }
    }

    // Estimate Pi using the ratio of points inside the circle
    // to the total number of points
    return (double)(inside_circle * 4) / total_points;
}

// Function to perform the calculations and print the results
void perform_calculation() {
    printf("Calculating the value of Pi using the Monte Carlo method:\n");
    printf("Total Points: %d\n\n", TOTAL_POINTS);

    double pi_estimate = estimate_pi(TOTAL_POINTS);
    printf("Estimated value of Pi: %.8f\n", pi_estimate);
    printf("Difference from actual Pi: %.8f\n", fabs(pi_estimate - M_PI));

    // Evaluate the error margin
    double error_margin = fabs(pi_estimate - M_PI) / M_PI * 100;
    printf("Percentage Error: %.8f%%\n", error_margin);
}

// Function to provide further insights on the results
void insights() {
    printf("\n** Insights **\n");
    printf("The value of Pi represents the ratio of a circle's circumference to its diameter.\n");
    printf("This program estimates Pi via random sampling, a perfect illustration of probabilistic modeling.\n");
    printf("As the number of points increases, the estimation becomes more accurate.\n");
    printf("This serves as a beautiful synthesis of mathematics and the probabilities inherent in geometry.\n");
}

int main() {
    // Seed the random number generator for better randomness (optional)
    srand((unsigned int)time(NULL));

    // Perform calculations
    perform_calculation();

    // Insights about the methods used and properties of Pi
    insights();

    return 0;
}