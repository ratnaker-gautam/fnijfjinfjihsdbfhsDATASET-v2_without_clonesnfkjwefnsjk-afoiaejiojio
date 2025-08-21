//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define DATE_LENGTH 11

typedef struct {
    char date[DATE_LENGTH];
    int steps;
    int calories;
} FitnessRecord;

typedef struct {
    char name[NAME_LENGTH];
    FitnessRecord records[MAX_RECORDS];
    int record_count;
} FitnessTracker;

void initialize_tracker(FitnessTracker* tracker, const char* name) {
    strncpy(tracker->name, name, NAME_LENGTH);
    tracker->record_count = 0;
}

void add_record(FitnessTracker* tracker, int steps, int calories) {
    if (tracker->record_count >= MAX_RECORDS) {
        printf("Maximum records reached. Cannot add more.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    snprintf(tracker->records[tracker->record_count].date, DATE_LENGTH, "%02d/%02d/%04d",
             t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
    tracker->records[tracker->record_count].steps = steps;
    tracker->records[tracker->record_count].calories = calories;
    tracker->record_count++;

    printf("Record added for %s: %d steps, %d calories on %s\n", 
           tracker->name, steps, calories, tracker->records[tracker->record_count - 1].date);
}

void show_records(FitnessTracker* tracker) {
    printf("\nFitness Records for %s:\n", tracker->name);
    printf("Date\t\tSteps\tCalories\n");
    for (int i = 0; i < tracker->record_count; i++) {
        printf("%s\t%d\t%d\n",
               tracker->records[i].date,
               tracker->records[i].steps,
               tracker->records[i].calories);
    }
}

float calculate_avg_steps(FitnessTracker* tracker) {
    if (tracker->record_count == 0) return 0;
    int total_steps = 0;
    for (int i = 0; i < tracker->record_count; i++) {
        total_steps += tracker->records[i].steps;
    }
    return (float)total_steps / tracker->record_count;
}

float calculate_avg_calories(FitnessTracker* tracker) {
    if (tracker->record_count == 0) return 0;
    int total_calories = 0;
    for (int i = 0; i < tracker->record_count; i++) {
        total_calories += tracker->records[i].calories;
    }
    return (float)total_calories / tracker->record_count;
}

void show_summary(FitnessTracker* tracker) {
    printf("\nSummary for %s:\n", tracker->name);
    printf("Total Records: %d\n", tracker->record_count);
    printf("Average Steps: %.2f\n", calculate_avg_steps(tracker));
    printf("Average Calories: %.2f\n", calculate_avg_calories(tracker));
}

int main() {
    FitnessTracker my_tracker;
    char name[NAME_LENGTH];
    int choice, steps, calories;

    printf("Enter your name: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline character
    initialize_tracker(&my_tracker, name);

    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add Record\n");
        printf("2. Show Records\n");
        printf("3. Show Summary\n");
        printf("4. Exit\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter steps: ");
                scanf("%d", &steps);
                printf("Enter calories: ");
                scanf("%d", &calories);
                add_record(&my_tracker, steps, calories);
                break;
            case 2:
                show_records(&my_tracker);
                break;
            case 3:
                show_summary(&my_tracker);
                break;
            case 4:
                printf("Exiting... Thank you for using Fitness Tracker!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}