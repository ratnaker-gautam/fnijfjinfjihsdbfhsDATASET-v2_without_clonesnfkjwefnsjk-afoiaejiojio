//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_USER_NAME_LENGTH 20
#define MAX_ACTIVITY_LENGTH 20
#define MAX_DURATION_LENGTH 10
#define MAX_DISTANCE_LENGTH 10
#define MAX_CALORIES_LENGTH 10
#define MAX_HEARTRATE_LENGTH 10

typedef struct {
    char user_name[MAX_USER_NAME_LENGTH];
    char activity[MAX_ACTIVITY_LENGTH];
    char duration[MAX_DURATION_LENGTH];
    char distance[MAX_DISTANCE_LENGTH];
    char calories[MAX_CALORIES_LENGTH];
    char heartrate[MAX_HEARTRATE_LENGTH];
} FitnessData;

int main() {
    FitnessData fitness_data;
    char input_buffer[MAX_LENGTH];
    int input_length;

    printf("Welcome to the Fitness Tracker!\n");
    printf("Please enter your name: ");
    fgets(fitness_data.user_name, MAX_USER_NAME_LENGTH, stdin);
    printf("Hello, %s! What activity did you do today?\n", fitness_data.user_name);
    fgets(fitness_data.activity, MAX_ACTIVITY_LENGTH, stdin);
    printf("How long did you do %s?\n", fitness_data.activity);
    fgets(fitness_data.duration, MAX_DURATION_LENGTH, stdin);
    printf("How far did you go during %s?\n", fitness_data.activity);
    fgets(fitness_data.distance, MAX_DISTANCE_LENGTH, stdin);
    printf("How many calories did you burn during %s?\n", fitness_data.activity);
    fgets(fitness_data.calories, MAX_CALORIES_LENGTH, stdin);
    printf("What was your heart rate during %s?\n", fitness_data.activity);
    fgets(fitness_data.heartrate, MAX_HEARTRATE_LENGTH, stdin);

    printf("\nYour fitness data for %s:\n", fitness_data.user_name);
    printf("Activity: %s\n", fitness_data.activity);
    printf("Duration: %s\n", fitness_data.duration);
    printf("Distance: %s\n", fitness_data.distance);
    printf("Calories burned: %s\n", fitness_data.calories);
    printf("Heart rate: %s\n", fitness_data.heartrate);

    return 0;
}