//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct to hold fitness data
typedef struct {
    char name[20];
    int age;
    float weight;
    float height;
    float bmi;
    float heart_rate;
    float steps;
    float distance;
    float calories_burned;
    time_t last_update;
} fitness_data;

// Function to initialize fitness data
void init_fitness_data(fitness_data *data) {
    strcpy(data->name, "Unknown");
    data->age = 0;
    data->weight = 0;
    data->height = 0;
    data->bmi = 0;
    data->heart_rate = 0;
    data->steps = 0;
    data->distance = 0;
    data->calories_burned = 0;
    data->last_update = 0;
}

// Function to update fitness data
void update_fitness_data(fitness_data *data, int age, float weight, float height, float bmi, float heart_rate, float steps, float distance, float calories_burned) {
    strcpy(data->name, "Unknown");
    data->age = age;
    data->weight = weight;
    data->height = height;
    data->bmi = bmi;
    data->heart_rate = heart_rate;
    data->steps = steps;
    data->distance = distance;
    data->calories_burned = calories_burned;
    data->last_update = time(NULL);
}

// Function to display fitness data
void display_fitness_data(fitness_data *data) {
    printf("Name: %s\n", data->name);
    printf("Age: %d\n", data->age);
    printf("Weight: %f\n", data->weight);
    printf("Height: %f\n", data->height);
    printf("BMI: %f\n", data->bmi);
    printf("Heart Rate: %f\n", data->heart_rate);
    printf("Steps: %f\n", data->steps);
    printf("Distance: %f\n", data->distance);
    printf("Calories Burned: %f\n", data->calories_burned);
    printf("Last Update: %s\n", ctime(&data->last_update));
}

// Function to calculate BMI
float calculate_bmi(float weight, float height) {
    float bmi = weight / (height * height);
    return bmi;
}

// Main function
int main() {
    fitness_data data;
    init_fitness_data(&data);
    update_fitness_data(&data, 25, 70, 170, 0, 0, 0, 0, 0);
    display_fitness_data(&data);
    return 0;
}