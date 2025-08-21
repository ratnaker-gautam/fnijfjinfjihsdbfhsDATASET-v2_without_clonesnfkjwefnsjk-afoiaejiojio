//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_ACTIVITIES 20
#define MAX_USER_NAME 50

struct activity {
    char name[MAX_ACTIVITIES];
    int calories;
};

struct workout {
    int date;
    int duration;
    struct activity activity[MAX_ACTIVITIES];
};

struct user {
    char name[MAX_USER_NAME];
    int workouts;
    struct workout workout[MAX_WORKOUTS];
};

void add_activity(struct activity *activity, char *name, int calories) {
    strcpy(activity->name, name);
    activity->calories = calories;
}

void add_workout(struct user *user, int date, int duration, char *activity_name) {
    strcpy(user->workout[user->workouts].activity[0].name, activity_name);
    user->workout[user->workouts].activity[0].calories = 0;
    user->workout[user->workouts].duration = duration;
    user->workout[user->workouts].date = date;
    user->workouts++;
}

int main() {
    struct user user;
    strcpy(user.name, "John Doe");
    user.workouts = 0;

    add_activity(&user.workout[0].activity[0], "Running", 500);
    add_activity(&user.workout[0].activity[1], "Jogging", 400);
    user.workout[0].duration = 30;
    user.workout[0].date = 20220101;
    user.workouts++;

    add_workout(&user, 20220102, 45, "Running");
    add_workout(&user, 20220103, 60, "Jogging");

    printf("User name: %s\n", user.name);
    printf("Total workouts: %d\n", user.workouts);

    for (int i = 0; i < user.workouts; i++) {
        printf("Workout %d:\n", i+1);
        printf("Date: %d-%02d-%02d\n", user.workout[i].date/10000, user.workout[i].date/100%100, user.workout[i].date%100);
        printf("Duration: %d minutes\n", user.workout[i].duration);
        printf("Activity: %s\n", user.workout[i].activity[0].name);
        printf("Calories burned: %d\n", user.workout[i].activity[0].calories);
        printf("\n");
    }

    return 0;
}