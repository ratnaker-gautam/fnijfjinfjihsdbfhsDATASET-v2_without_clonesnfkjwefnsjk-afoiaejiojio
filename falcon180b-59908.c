//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct FitnessTracker {
    char name[100];
    int age;
    float weight;
    float height;
    int steps;
    int calories;
};

void initFitnessTracker(struct FitnessTracker* ft) {
    strcpy(ft->name, "Unknown");
    ft->age = 0;
    ft->weight = 0;
    ft->height = 0;
    ft->steps = 0;
    ft->calories = 0;
}

void setName(struct FitnessTracker* ft, char* name) {
    strcpy(ft->name, name);
}

void setAge(struct FitnessTracker* ft, int age) {
    ft->age = age;
}

void setWeight(struct FitnessTracker* ft, float weight) {
    ft->weight = weight;
}

void setHeight(struct FitnessTracker* ft, float height) {
    ft->height = height;
}

void setSteps(struct FitnessTracker* ft, int steps) {
    ft->steps = steps;
}

void setCalories(struct FitnessTracker* ft, int calories) {
    ft->calories = calories;
}

void printFitnessTracker(struct FitnessTracker* ft) {
    printf("Name: %s\n", ft->name);
    printf("Age: %d\n", ft->age);
    printf("Weight: %0.2f\n", ft->weight);
    printf("Height: %0.2f\n", ft->height);
    printf("Steps: %d\n", ft->steps);
    printf("Calories: %d\n", ft->calories);
}

int main() {
    struct FitnessTracker ft;
    initFitnessTracker(&ft);
    setName(&ft, "John Doe");
    setAge(&ft, 30);
    setWeight(&ft, 80.5);
    setHeight(&ft, 1.8);
    setSteps(&ft, 10000);
    setCalories(&ft, 500);
    printFitnessTracker(&ft);
    return 0;
}