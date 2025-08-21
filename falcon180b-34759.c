//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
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

// Function to initialize a new workout session
void init_workout_session(WorkoutSession *session) {
    session->num_exercises = 0;
}

// Function to add a new exercise to the workout session
void add_exercise(WorkoutSession *session, char *name, int duration) {
    if (session->num_exercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(session->exercises[session->num_exercises].name, name);
    session->exercises[session->num_exercises].duration = duration;
    session->exercises[session->num_exercises].start_time = time(NULL);
    session->num_exercises++;
}

// Function to end the current exercise and record its duration
void end_exercise(WorkoutSession *session) {
    if (session->num_exercises == 0) {
        printf("Error: No exercise in progress.\n");
        return;
    }

    time_t end_time = time(NULL);
    session->exercises[session->num_exercises - 1].end_time = end_time;
    session->exercises[session->num_exercises - 1].duration = difftime(end_time, session->exercises[session->num_exercises - 1].start_time);
}

// Function to display the summary of the workout session
void display_summary(WorkoutSession *session) {
    printf("Workout Session Summary:\n");
    printf("------------------------\n");

    if (session->num_exercises == 0) {
        printf("No exercises performed.\n");
        return;
    }

    printf("Total number of exercises: %d\n", session->num_exercises);
    printf("Total duration of workout: %d seconds\n", session->exercises[0].duration);

    for (int i = 0; i < session->num_exercises; i++) {
        printf("Exercise %d: %s\n", i + 1, session->exercises[i].name);
        printf("Duration: %d seconds\n", session->exercises[i].duration);
    }
}

int main() {
    WorkoutSession session;
    init_workout_session(&session);

    add_exercise(&session, "Jogging", 30);
    add_exercise(&session, "Push-ups", 20);
    add_exercise(&session, "Squats", 15);

    end_exercise(&session);
    end_exercise(&session);
    end_exercise(&session);

    display_summary(&session);

    return 0;
}