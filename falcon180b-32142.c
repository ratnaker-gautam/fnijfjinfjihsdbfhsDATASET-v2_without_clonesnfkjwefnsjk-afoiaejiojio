//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of fitness activities to track
#define MAX_ACTIVITIES 10

// Define the structure for a fitness activity
typedef struct {
    char name[50];
    time_t start_time;
    time_t end_time;
    int duration;
} FitnessActivity;

// Function to get the current time as a string
char* get_current_time(void) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char time_str[20];
    strftime(time_str, 20, "%Y-%m-%d %H:%M:%S", tm);
    return strdup(time_str);
}

// Function to initialize the fitness tracker
void init_fitness_tracker(FitnessActivity* activities) {
    for (int i = 0; i < MAX_ACTIVITIES; i++) {
        activities[i].name[0] = '\0';
        activities[i].start_time = 0;
        activities[i].end_time = 0;
        activities[i].duration = 0;
    }
}

// Function to add a new fitness activity
void add_fitness_activity(FitnessActivity* activities, char* name) {
    for (int i = 0; i < MAX_ACTIVITIES; i++) {
        if (activities[i].name[0] == '\0') {
            strcpy(activities[i].name, name);
            activities[i].start_time = time(NULL);
            break;
        }
    }
}

// Function to end a fitness activity
void end_fitness_activity(FitnessActivity* activities, char* name) {
    for (int i = 0; i < MAX_ACTIVITIES; i++) {
        if (strcmp(activities[i].name, name) == 0) {
            activities[i].end_time = time(NULL);
            activities[i].duration = difftime(activities[i].end_time, activities[i].start_time);
            break;
        }
    }
}

// Function to print the fitness activities
void print_fitness_activities(FitnessActivity* activities) {
    printf("Fitness Activities:\n");
    for (int i = 0; i < MAX_ACTIVITIES; i++) {
        if (activities[i].name[0]!= '\0') {
            printf("Name: %s\n", activities[i].name);
            printf("Start Time: %s\n", ctime(&activities[i].start_time));
            printf("End Time: %s\n", ctime(&activities[i].end_time));
            printf("Duration: %d seconds\n\n", activities[i].duration);
        }
    }
}

int main() {
    FitnessActivity activities[MAX_ACTIVITIES];
    init_fitness_tracker(activities);

    char input[100];
    while (1) {
        printf("Enter a fitness activity (or type 'quit' to exit): ");
        scanf("%s", input);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        add_fitness_activity(activities, input);
    }

    print_fitness_activities(activities);

    return 0;
}