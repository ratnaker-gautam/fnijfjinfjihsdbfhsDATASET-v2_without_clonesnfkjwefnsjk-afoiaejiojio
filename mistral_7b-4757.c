//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ACTIVITIES 10

typedef struct {
    char name[50];
    float weight;
    char activity[20];
    float duration;
    float calories;
} FitnessTracker;

float calculateCalories(float weight, float duration, char activity[20]) {
    float calories;

    if (strcmp(activity, "Running") == 0) {
        calories = 0.2 * weight * pow(duration, 2.1);
    } else if (strcmp(activity, "Swimming") == 0) {
        calories = 0.074 * weight * pow(duration, 2.0);
    } else if (strcmp(activity, "Cycling") == 0) {
        calories = 0.1 * weight * pow(duration, 1.8);
    } else if (strcmp(activity, "Walking") == 0) {
        calories = 0.037 * weight * pow(duration, 1.4);
    } else {
        printf("Invalid activity! Please choose from Running, Swimming, Cycling, or Walking.\n");
        exit(1);
    }

    return calories;
}

int main() {
    FitnessTracker users[MAX_ACTIVITIES];
    int count = 0;

    while (count < MAX_ACTIVITIES) {
        printf("Enter your name: ");
        scanf("%s", users[count].name);

        printf("Enter your weight (kg): ");
        scanf("%f", &users[count].weight);

        printf("Choose an activity: Running, Swimming, Cycling, or Walking: ");
        scanf("%s", users[count].activity);

        printf("Enter duration (minutes): ");
        scanf("%f", &users[count].duration);

        users[count].calories = calculateCalories(users[count].weight, users[count].duration, users[count].activity);
        count++;
    }

    printf("\nFitness Tracker Report\n");
    printf("------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("\nName: %s\n", users[i].name);
        printf("Weight: %.2f kg\n", users[i].weight);
        printf("Activity: %s\n", users[i].activity);
        printf("Duration: %.2f minutes\n", users[i].duration);
        printf("Calories Burned: %.2f\n", users[i].calories);
    }

    return 0;
}