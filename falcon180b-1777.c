//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_USER_NUM 10
#define MAX_HISTORY_NUM 100
#define MAX_ACTIVITY_NUM 100
#define ACTIVITY_TYPE_NUM 5

// user information
typedef struct {
    char name[20];
    int age;
    int gender;
    int weight;
    int height;
} User;

// activity information
typedef struct {
    char name[20];
    int duration;
    int calories;
} Activity;

// fitness tracker information
typedef struct {
    User user;
    int historyNum;
    Activity history[MAX_HISTORY_NUM];
} FitnessTracker;

// function prototypes
void initTracker(FitnessTracker* tracker);
void addActivity(FitnessTracker* tracker, const char* name, int duration, int calories);
void printHistory(const FitnessTracker* tracker);
void printUserInfo(const User* user);
void printActivityInfo(const Activity* activity);

// main function
int main() {
    // initialize fitness tracker
    FitnessTracker tracker;
    initTracker(&tracker);

    // add activities
    addActivity(&tracker, "Running", 30, 200);
    addActivity(&tracker, "Swimming", 45, 300);
    addActivity(&tracker, "Cycling", 60, 400);

    // print history
    printf("History:\n");
    printHistory(&tracker);

    // print user information
    printf("\nUser Information:\n");
    printUserInfo(&tracker.user);

    return 0;
}

// initialize fitness tracker
void initTracker(FitnessTracker* tracker) {
    strcpy(tracker->user.name, "John Doe");
    tracker->user.age = 30;
    tracker->user.gender = 1;
    tracker->user.weight = 80;
    tracker->user.height = 180;

    tracker->historyNum = 0;
    memset(tracker->history, 0, sizeof(tracker->history));
}

// add activity
void addActivity(FitnessTracker* tracker, const char* name, int duration, int calories) {
    if (tracker->historyNum >= MAX_HISTORY_NUM) {
        printf("History is full.\n");
        return;
    }

    Activity activity;
    strcpy(activity.name, name);
    activity.duration = duration;
    activity.calories = calories;

    tracker->history[tracker->historyNum++] = activity;
}

// print history
void printHistory(const FitnessTracker* tracker) {
    printf("History:\n");
    for (int i = 0; i < tracker->historyNum; i++) {
        printf("%d. %s (%d minutes, %d calories)\n", i + 1, tracker->history[i].name, tracker->history[i].duration, tracker->history[i].calories);
    }
}

// print user information
void printUserInfo(const User* user) {
    printf("Name: %s\n", user->name);
    printf("Age: %d\n", user->age);
    printf("Gender: %s\n", user->gender == 1? "Male" : "Female");
    printf("Weight: %d kg\n", user->weight);
    printf("Height: %d cm\n", user->height);
}

// print activity information
void printActivityInfo(const Activity* activity) {
    printf("Name: %s\n", activity->name);
    printf("Duration: %d minutes\n", activity->duration);
    printf("Calories: %d\n", activity->calories);
}