//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TRIALS 1000000 // maximum number of trials
#define MIN_DISTANCE 0.1 // minimum distance from Earth in astronomical units
#define MAX_DISTANCE 1000 // maximum distance from Earth in astronomical units
#define TRIAL_INTERVAL 0.1 // interval between each trial
#define PI 3.14159265358979323846 // value of pi

int main() {
    double distance, x, y; // variables for distance, x and y coordinates
    int i, j, count = 0; // variables for loop iteration and count of successful trials
    srand(time(NULL)); // seed the random number generator with the current time

    for (i = 0; i < MAX_TRIALS; i++) {
        // generate a random x and y coordinate within the range of -1 to 1
        x = rand() % 2001 - 1000;
        y = rand() % 2001 - 1000;

        // calculate the distance from the origin using the Pythagorean theorem
        distance = sqrt(x*x + y*y);

        // check if the distance is within the range of 0.1 to 1000 astronomical units
        if (distance >= MIN_DISTANCE && distance <= MAX_DISTANCE) {
            // calculate the angle between the vector and the x-axis
            double angle = atan2(y, x);

            // check if the angle is within the range of 0 to 2*pi
            if (angle >= 0 && angle <= 2*PI) {
                // check if the vector is pointing towards Earth
                if (angle >= 0 && angle <= PI) {
                    // increment the count of successful trials
                    count++;
                }
            }
        }
    }

    // calculate the probability of an alien invasion
    double probability = (double)count / MAX_TRIALS;

    // print the results
    printf("Alien Invasion Probability Calculator\n");
    printf("Minimum distance from Earth: %.2f astronomical units\n", MIN_DISTANCE);
    printf("Maximum distance from Earth: %.2f astronomical units\n", MAX_DISTANCE);
    printf("Number of trials: %d\n", MAX_TRIALS);
    printf("Successful trials: %d\n", count);
    printf("Probability of alien invasion: %.4f\n", probability);

    return 0;
}