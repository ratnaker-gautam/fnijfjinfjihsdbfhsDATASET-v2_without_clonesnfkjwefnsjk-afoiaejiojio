//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACTIVITIES 10
#define MAX_ACTIVITY_NAME_LENGTH 50
#define MAX_ACTIVITY_DURATION 24*60*60

typedef struct {
    char name[MAX_ACTIVITY_NAME_LENGTH];
    int duration;
} Activity;

typedef struct {
    int num_activities;
    Activity activities[MAX_ACTIVITIES];
} FitnessTracker;

void initialize_fitness_tracker(FitnessTracker *ft) {
    ft->num_activities = 0;
}

void add_activity(FitnessTracker *ft, char *name, int duration) {
    if (ft->num_activities >= MAX_ACTIVITIES) {
        printf("Error: Cannot add more activities.\n");
        return;
    }
    strncpy(ft->activities[ft->num_activities].name, name, MAX_ACTIVITY_NAME_LENGTH);
    ft->activities[ft->num_activities].duration = duration;
    ft->num_activities++;
}

void print_activities(FitnessTracker ft) {
    printf("Activities:\n");
    for (int i = 0; i < ft.num_activities; i++) {
        printf("%s - %d minutes\n", ft.activities[i].name, ft.activities[i].duration);
    }
}

int main() {
    FitnessTracker ft;
    initialize_fitness_tracker(&ft);

    add_activity(&ft, "Running", 30);
    add_activity(&ft, "Swimming", 45);
    add_activity(&ft, "Cycling", 60);

    print_activities(ft);

    return 0;
}