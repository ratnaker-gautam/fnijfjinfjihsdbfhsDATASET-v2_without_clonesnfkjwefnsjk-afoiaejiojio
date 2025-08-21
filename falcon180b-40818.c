//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION 1000 // in seconds

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration; // in seconds
} workout_t;

workout_t workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout() {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Max number of workouts reached.\n");
        return;
    }

    char name[MAX_WORKOUT_NAME_LENGTH];
    printf("Enter workout name: ");
    scanf("%s", name);

    int duration;
    printf("Enter workout duration (in seconds): ");
    scanf("%d", &duration);

    if (duration > MAX_WORKOUT_DURATION) {
        printf("Workout duration too long.\n");
        return;
    }

    strncpy(workouts[num_workouts].name, name, MAX_WORKOUT_NAME_LENGTH);
    workouts[num_workouts].duration = duration;
    num_workouts++;

    printf("Workout added.\n");
}

void view_workouts() {
    printf("Workouts:\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s: %d seconds\n", workouts[i].name, workouts[i].duration);
    }
}

void start_workout(int index) {
    if (index >= num_workouts || index < 0) {
        printf("Invalid workout index.\n");
        return;
    }

    time_t start_time = time(NULL);
    while (difftime(time(NULL), start_time) < workouts[index].duration) {
        printf("Working out...\n");
        sleep(1);
    }

    printf("Workout complete!\n");
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Fitness Tracker\n");
        printf("1. Add workout\n");
        printf("2. View workouts\n");
        printf("3. Start workout\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_workout();
                break;
            case 2:
                view_workouts();
                break;
            case 3:
                int index;
                printf("Enter workout index: ");
                scanf("%d", &index);
                start_workout(index);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}