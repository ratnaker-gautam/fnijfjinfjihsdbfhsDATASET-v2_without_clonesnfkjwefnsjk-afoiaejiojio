//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct UserData {
    char name[50];
    int age;
    float weight;
    int steps;
    float calories;
    float distance;
} UserData;

void displayUserData(UserData user) {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Weight: %.2f kg\n", user.weight);
    printf("Steps: %d\n", user.steps);
    printf("Calories Burned: %.2f kcal\n", user.calories);
    printf("Distance: %.2f km\n", user.distance);
}

void addUserData(UserData* user, int steps, float calories, float distance) {
    user->steps += steps;
    user->calories += calories;
    user->distance += distance;
}

int main() {
    UserData user1 = {"John Doe", 30, 75.0};
    UserData user2 = {"Jane Doe", 25, 60.0};

    int stepsPerDay = 5000;
    float caloriesPerStep = 0.2;
    float distancePerStep = 0.05;

    for (int i = 0; i < 30; i++) {
        addUserData(&user1, stepsPerDay, caloriesPerStep * stepsPerDay, distancePerStep * stepsPerDay);
        addUserData(&user2, stepsPerDay, caloriesPerStep * stepsPerDay, distancePerStep * stepsPerDay);
    }

    printf("User 1 Data:\n");
    displayUserData(user1);

    printf("\nUser 2 Data:\n");
    displayUserData(user2);

    return 0;
}