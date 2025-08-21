//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    time_t start_time;
    time_t end_time;
} Exercise;

// Define the structure for a workout session
typedef struct {
    int num_exercises;
    Exercise exercises[MAX_EXERCISES];
} WorkoutSession;

// Function to initialize a workout session
void init_workout_session(WorkoutSession* session) {
    session->num_exercises = 0;
}

// Function to add an exercise to a workout session
void add_exercise(WorkoutSession* session, char* name, int duration) {
    if (session->num_exercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(session->exercises[session->num_exercises].name, name);
    session->exercises[session->num_exercises].duration = duration;
    session->exercises[session->num_exercises].start_time = time(NULL);
    session->num_exercises++;
}

// Function to end an exercise in a workout session
void end_exercise(WorkoutSession* session) {
    if (session->num_exercises == 0) {
        printf("Error: No exercise started.\n");
        return;
    }

    session->exercises[session->num_exercises - 1].end_time = time(NULL);
}

// Function to print the summary of a workout session
void print_workout_summary(WorkoutSession* session) {
    printf("Workout Summary:\n");
    printf("-----------------\n");

    int total_duration = 0;
    for (int i = 0; i < session->num_exercises; i++) {
        printf("Exercise %d: %s (%d seconds)\n", i + 1, session->exercises[i].name, session->exercises[i].duration);
        total_duration += session->exercises[i].duration;
    }

    printf("Total workout duration: %d seconds\n", total_duration);
}

int main() {
    WorkoutSession session;
    init_workout_session(&session);

    add_exercise(&session, "Running", 30);
    add_exercise(&session, "Cycling", 45);
    add_exercise(&session, "Swimming", 60);

    end_exercise(&session);
    end_exercise(&session);
    end_exercise(&session);

    print_workout_summary(&session);

    return 0;
}