//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359

int main() {
    double heartRate;
    double stepsTaken;
    double distanceWalked;
    double caloriesBurned;
    double timeElapsed;
    double speed;
    double incline;
    double resistance;

    //initialize variables
    heartRate = 0;
    stepsTaken = 0;
    distanceWalked = 0;
    caloriesBurned = 0;
    timeElapsed = 0;
    speed = 0;
    incline = 0;
    resistance = 0;

    //get user input for heart rate
    printf("Enter your heart rate: ");
    scanf("%lf", &heartRate);

    //get user input for steps taken
    printf("Enter the number of steps taken: ");
    scanf("%lf", &stepsTaken);

    //get user input for distance walked
    printf("Enter the distance walked in meters: ");
    scanf("%lf", &distanceWalked);

    //calculate calories burned
    caloriesBurned = heartRate * 0.0175 * stepsTaken * distanceWalked;

    //get user input for time elapsed
    printf("Enter the time elapsed in minutes: ");
    scanf("%lf", &timeElapsed);

    //calculate speed
    speed = distanceWalked / timeElapsed;

    //calculate incline
    printf("Enter the incline in degrees: ");
    scanf("%lf", &incline);

    //calculate resistance
    printf("Enter the resistance level: ");
    scanf("%lf", &resistance);

    //calculate calories burned based on incline and resistance
    caloriesBurned += (incline * 0.1) * (distanceWalked * 0.0175 * timeElapsed) * resistance;

    //print the results
    printf("Your heart rate: %lf\n", heartRate);
    printf("Number of steps taken: %lf\n", stepsTaken);
    printf("Distance walked: %lf meters\n", distanceWalked);
    printf("Calories burned: %lf\n", caloriesBurned);
    printf("Time elapsed: %lf minutes\n", timeElapsed);
    printf("Speed: %lf meters/minute\n", speed);
    printf("Incline: %lf degrees\n", incline);
    printf("Resistance level: %lf\n", resistance);
    printf("Calories burned based on incline and resistance: %lf\n", caloriesBurned);

    return 0;
}