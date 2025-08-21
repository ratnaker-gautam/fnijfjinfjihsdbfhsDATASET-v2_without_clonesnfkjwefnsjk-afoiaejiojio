//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION_MINUTES 120

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration_minutes;
} Workout;

int main() {

    char input_buffer[100];
    int input_length;

    Workout workouts[MAX_WORKOUTS];
    int num_workouts = 0;

    while (1) {
        printf("Enter a workout name (or type 'quit' to exit):\n");
        fgets(input_buffer, 100, stdin);
        input_length = strlen(input_buffer);

        if (input_length > 0 && input_buffer[input_length - 1] == '\n') {
            input_buffer[input_length - 1] = '\0';
            input_length--;
        }

        if (strcmp(input_buffer, "quit") == 0) {
            break;
        }

        if (num_workouts >= MAX_WORKOUTS) {
            printf("Maximum number of workouts reached.\n");
            continue;
        }

        printf("Enter the duration of the workout in minutes:\n");
        fgets(input_buffer, 100, stdin);
        input_length = strlen(input_buffer);

        if (input_length > 0 && input_buffer[input_length - 1] == '\n') {
            input_buffer[input_length - 1] = '\0';
            input_length--;
        }

        int duration_minutes = atoi(input_buffer);

        if (duration_minutes <= 0 || duration_minutes > MAX_WORKOUT_DURATION_MINUTES) {
            printf("Invalid workout duration.\n");
            continue;
        }

        strcpy(workouts[num_workouts].name, input_buffer);
        workouts[num_workouts].duration_minutes = duration_minutes;
        num_workouts++;
    }

    printf("Workouts:\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s (%d minutes)\n", workouts[i].name, workouts[i].duration_minutes);
    }

    return 0;
}