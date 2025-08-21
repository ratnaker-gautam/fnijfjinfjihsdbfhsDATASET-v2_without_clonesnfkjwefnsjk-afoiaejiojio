//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXERCISE_NAME_LEN 50
#define MAX_EXERCISE_COUNT 10
#define MAX_USER_NAME_LEN 50

typedef struct {
    char name[MAX_EXERCISE_NAME_LEN];
    int count;
} Exercise;

typedef struct {
    char name[MAX_USER_NAME_LEN];
    Exercise exercises[MAX_EXERCISE_COUNT];
} User;

void init_exercise(Exercise* exercise, char* name) {
    strcpy(exercise->name, name);
    exercise->count = 0;
}

void init_user(User* user, char* name) {
    strcpy(user->name, name);
    for (int i = 0; i < MAX_EXERCISE_COUNT; i++) {
        init_exercise(&user->exercises[i], "");
    }
}

void add_exercise(User* user, char* exercise_name) {
    for (int i = 0; i < MAX_EXERCISE_COUNT; i++) {
        if (strcmp(user->exercises[i].name, "") == 0) {
            strcpy(user->exercises[i].name, exercise_name);
            break;
        }
    }
}

void add_exercise_count(User* user, char* exercise_name) {
    for (int i = 0; i < MAX_EXERCISE_COUNT; i++) {
        if (strcmp(user->exercises[i].name, exercise_name) == 0) {
            user->exercises[i].count++;
            break;
        }
    }
}

void display_exercises(User* user) {
    printf("Exercises:\n");
    for (int i = 0; i < MAX_EXERCISE_COUNT; i++) {
        if (strcmp(user->exercises[i].name, "")!= 0) {
            printf("%s: %d\n", user->exercises[i].name, user->exercises[i].count);
        }
    }
}

int main() {
    User user;
    init_user(&user, "John Doe");
    add_exercise(&user, "Push-ups");
    add_exercise(&user, "Squats");
    add_exercise_count(&user, "Push-ups");
    add_exercise_count(&user, "Squats");
    add_exercise_count(&user, "Push-ups");
    add_exercise_count(&user, "Squats");
    display_exercises(&user);
    return 0;
}