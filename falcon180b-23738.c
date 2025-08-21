//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: optimized
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

typedef struct {
    char name[50];
    int age;
    float height;
    float weight;
    int bmi;
    int steps;
    int calories;
    time_t last_updated;
} User;

User user;

void initUser() {
    user.age = 0;
    user.height = 0;
    user.weight = 0;
    user.bmi = 0;
    user.steps = 0;
    user.calories = 0;
    user.last_updated = 0;
    strcpy(user.name, "Unknown");
}

void updateUser() {
    time_t current_time = time(NULL);
    if (user.last_updated == 0 || (current_time - user.last_updated) >= 86400) {
        user.last_updated = current_time;
        user.steps = 0;
        user.calories = 0;
    }
}

void setUserName(char *name) {
    strcpy(user.name, name);
}

void setUserAge(int age) {
    user.age = age;
}

void setUserHeight(float height) {
    user.height = height;
    user.bmi = (user.weight / (user.height * user.height)) * 703;
}

void setUserWeight(float weight) {
    user.weight = weight;
    user.bmi = (user.weight / (user.height * user.height)) * 703;
}

void setUserSteps(int steps) {
    user.steps = steps;
    user.calories = steps * 0.0425 * user.weight;
}

void printUserInfo() {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Height: %0.2f cm\n", user.height);
    printf("Weight: %0.2f kg\n", user.weight);
    printf("BMI: %0.2f\n", user.bmi);
    printf("Steps: %d\n", user.steps);
    printf("Calories: %d\n", user.calories);
    printf("Last updated: %s", ctime(&user.last_updated));
}

int main() {
    initUser();
    setUserName("John Doe");
    setUserAge(30);
    setUserHeight(175.0);
    setUserWeight(80.0);
    setUserSteps(10000);
    printUserInfo();
    updateUser();
    setUserSteps(15000);
    printUserInfo();
    return 0;
}