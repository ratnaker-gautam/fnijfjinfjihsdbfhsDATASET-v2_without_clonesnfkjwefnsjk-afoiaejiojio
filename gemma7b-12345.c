//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STEPS 1000
#define MAX_DISTANCE 50

int main()
{
    int stepsTaken = 0;
    int distanceTraveled = 0;
    int timeSpent = 0;
    char timestamp[20];

    time_t t = time(NULL);
    strftime(timestamp, 20, "%H:%M:%S", localtime(&t));

    printf("---------------------------------------------------------\n");
    printf("C Fitness Tracker - Version 1.0.0\n");
    printf("---------------------------------------------------------\n");
    printf("Date: %s\n", timestamp);

    printf("Enter the number of steps taken: ");
    scanf("%d", &stepsTaken);

    printf("Enter the distance traveled in kilometers: ");
    scanf("%d", &distanceTraveled);

    printf("Enter the time spent exercising in minutes: ");
    scanf("%d", &timeSpent);

    stepsTaken = validateSteps(stepsTaken);
    distanceTraveled = validateDistance(distanceTraveled);
    timeSpent = validateTime(timeSpent);

    calculateStats(stepsTaken, distanceTraveled, timeSpent);

    printf("---------------------------------------------------------\n");
    printf("Summary:\n");
    printf("Number of steps taken: %d\n", stepsTaken);
    printf("Distance traveled: %.2f kilometers\n", (double)distanceTraveled);
    printf("Time spent exercising: %d minutes\n", timeSpent);

    printf("Total calories burned: %d\n", calculateCalories(stepsTaken, distanceTraveled, timeSpent));

    printf("---------------------------------------------------------\n");
    printf("Thank you for using the C Fitness Tracker!\n");
    printf("---------------------------------------------------------\n");

    return 0;
}

int validateSteps(int steps)
{
    if (steps < 0 || steps > MAX_STEPS)
    {
        printf("Error: Invalid number of steps.\n");
        steps = 0;
    }

    return steps;
}

int validateDistance(int distance)
{
    if (distance < 0 || distance > MAX_DISTANCE)
    {
        printf("Error: Invalid distance.\n");
        distance = 0;
    }

    return distance;
}

int validateTime(int time)
{
    if (time < 0)
    {
        printf("Error: Invalid time.\n");
        time = 0;
    }

    return time;
}

void calculateStats(int stepsTaken, int distanceTraveled, int timeSpent)
{
    int totalDistance = distanceTraveled * 1000;
    int totalTime = timeSpent * 60;
    int averageStepsPerMinute = stepsTaken / totalTime;
    int totalCalories = calculateCalories(stepsTaken, distanceTraveled, timeSpent);

    printf("Total distance traveled: %.2f kilometers\n", (double)totalDistance);
    printf("Total time spent exercising: %d hours\n", totalTime / 60);
    printf("Average number of steps taken per minute: %d\n", averageStepsPerMinute);
    printf("Total calories burned: %d\n", totalCalories);
}

int calculateCalories(int stepsTaken, int distanceTraveled, int timeSpent)
{
    int totalCalories = 0;

    totalCalories = (stepsTaken * 0.03) + (distanceTraveled * 0.06) + (timeSpent * 0.01);

    return totalCalories;
}