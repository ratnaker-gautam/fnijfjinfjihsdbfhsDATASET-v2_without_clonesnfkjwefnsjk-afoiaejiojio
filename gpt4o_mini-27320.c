//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100

typedef struct {
    char date[11]; // Format: YYYY-MM-DD
    int steps;
    float distance; // in kilometers
    int calories; // calories burned
} FitnessRecord;

typedef struct {
    FitnessRecord records[MAX_RECORDS];
    int count;
} FitnessTracker;

void initializeTracker(FitnessTracker *tracker) {
    tracker->count = 0;
}

void addRecord(FitnessTracker *tracker, const char *date, int steps, float distance, int calories) {
    if (tracker->count >= MAX_RECORDS) {
        printf("Fitness record limit reached!\n");
        return;
    }
    
    FitnessRecord *record = &tracker->records[tracker->count++];
    strcpy(record->date, date);
    record->steps = steps;
    record->distance = distance;
    record->calories = calories;
}

void displayRecords(const FitnessTracker *tracker) {
    printf("\nFitness Records:\n");
    printf("----------------------------------------------------------\n");
    printf("| Date       | Steps | Distance (km) | Calories Burned |\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        const FitnessRecord *rec = &tracker->records[i];
        printf("| %-10s | %-5d | %-13.2f | %-15d |\n", 
               rec->date, rec->steps, rec->distance, rec->calories);
    }
    printf("----------------------------------------------------------\n");
}

void saveRecordsToFile(const FitnessTracker *tracker) {
    FILE *file = fopen("fitness_records.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        const FitnessRecord *rec = &tracker->records[i];
        fprintf(file, "%s,%d,%.2f,%d\n", rec->date, rec->steps, rec->distance, rec->calories);
    }

    fclose(file);
    printf("Records saved to fitness_records.txt\n");
}

void loadRecordsFromFile(FitnessTracker *tracker) {
    FILE *file = fopen("fitness_records.txt", "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return;
    }

    while (fscanf(file, "%10[^,],%d,%f,%d\n",
                  tracker->records[tracker->count].date,
                  &tracker->records[tracker->count].steps,
                  &tracker->records[tracker->count].distance,
                  &tracker->records[tracker->count].calories) == 4) {
        tracker->count++;
        if (tracker->count >= MAX_RECORDS) {
            break; // Prevent overflow
        }
    }

    fclose(file);
    printf("Records loaded from fitness_records.txt\n");
}

void menu() {
    printf("\n--- Fitness Tracker Menu ---\n");
    printf("1. Add Record\n");
    printf("2. Display Records\n");
    printf("3. Save Records to File\n");
    printf("4. Load Records from File\n");
    printf("5. Exit\n");
    printf("-----------------------------\n");
}

int main() {
    FitnessTracker tracker;
    initializeTracker(&tracker);
    int choice;

    do {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char date[11];
                int steps;
                float distance;
                int calories;

                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                printf("Enter distance (km): ");
                scanf("%f", &distance);
                printf("Enter calories burned: ");
                scanf("%d", &calories);

                addRecord(&tracker, date, steps, distance, calories);
                break;
            }
            case 2:
                displayRecords(&tracker);
                break;
            case 3:
                saveRecordsToFile(&tracker);
                break;
            case 4:
                loadRecordsFromFile(&tracker);
                break;
            case 5:
                printf("Exiting the Fitness Tracker.\n");
                break;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}