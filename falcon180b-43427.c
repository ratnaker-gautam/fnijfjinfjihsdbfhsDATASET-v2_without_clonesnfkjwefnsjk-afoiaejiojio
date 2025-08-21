//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORKOUTS 100
#define MAX_EXERCISES 100
#define MAX_WORKOUT_NAME_LENGTH 100
#define MAX_EXERCISE_NAME_LENGTH 100
#define MAX_REPS 1000
#define MAX_SETS 100
#define MAX_DURATION 1000
#define MAX_DISTANCE 1000
#define MAX_CALORIES 1000
#define MAX_NOTES_LENGTH 1000

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int reps;
    int sets;
    int duration;
    int distance;
    int calories;
    char notes[MAX_NOTES_LENGTH];
} Workout;

typedef struct {
    char name[MAX_EXERCISE_NAME_LENGTH];
    int reps;
    int sets;
    int duration;
    int distance;
    int calories;
} Exercise;

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} DateTime;

int main() {
    DateTime currentDateTime;
    time_t now = time(NULL);
    localtime_r(&now, &currentDateTime);
    printf("Current date and time: %d-%02d-%02d %02d:%02d:%02d\n", currentDateTime.year, currentDateTime.month, currentDateTime.day, currentDateTime.hour, currentDateTime.minute, currentDateTime.second);

    return 0;
}