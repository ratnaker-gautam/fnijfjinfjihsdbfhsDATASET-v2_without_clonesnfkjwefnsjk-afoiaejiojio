//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11]; // Format: YYYY-MM-DD
    int steps;
    float distance; // in kilometers
    int calories;
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} FitnessTracker;

void addEntry(FitnessTracker *tracker);
void viewEntries(const FitnessTracker *tracker);
void calculateStats(const FitnessTracker *tracker);
void saveToFile(const FitnessTracker *tracker, const char *filename);
void loadFromFile(FitnessTracker *tracker, const char *filename);

int main() {
    FitnessTracker tracker = {0};
    int choice;

    loadFromFile(&tracker, "fitness_data.txt");

    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Calculate Stats\n");
        printf("4. Save Data\n");
        printf("5. Exit\n");
        printf("Please choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                addEntry(&tracker);
                break;
            case 2:
                viewEntries(&tracker);
                break;
            case 3:
                calculateStats(&tracker);
                break;
            case 4:
                saveToFile(&tracker, "fitness_data.txt");
                break;
            case 5:
                printf("Exiting the program. Have a nice day!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void addEntry(FitnessTracker *tracker) {
    if (tracker->count >= MAX_ENTRIES) {
        printf("Maximum entries reached, cannot add more.\n");
        return;
    }

    Entry newEntry;
    printf("Enter the date (YYYY-MM-DD): ");
    fgets(newEntry.date, sizeof(newEntry.date), stdin);
    newEntry.date[strcspn(newEntry.date, "\n")] = 0; // Remove newline character

    printf("Enter the number of steps: ");
    scanf("%d", &newEntry.steps);
    printf("Enter the distance traveled (in km): ");
    scanf("%f", &newEntry.distance);
    printf("Enter the calories burned: ");
    scanf("%d", &newEntry.calories);
    getchar(); // To consume the newline character
    
    tracker->entries[tracker->count++] = newEntry;
    printf("Entry added successfully!\n");
}

void viewEntries(const FitnessTracker *tracker) {
    if (tracker->count == 0) {
        printf("No entries available.\n");
        return;
    }

    printf("\n-- Fitness Tracker Entries --\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("Date: %s | Steps: %d | Distance: %.2f km | Calories: %d\n",
                tracker->entries[i].date, tracker->entries[i].steps,
                tracker->entries[i].distance, tracker->entries[i].calories);
    }
}

void calculateStats(const FitnessTracker *tracker) {
    if (tracker->count == 0) {
        printf("No data available to calculate statistics.\n");
        return;
    }

    int totalSteps = 0;
    float totalDistance = 0.0;
    int totalCalories = 0;

    for (int i = 0; i < tracker->count; i++) {
        totalSteps += tracker->entries[i].steps;
        totalDistance += tracker->entries[i].distance;
        totalCalories += tracker->entries[i].calories;
    }

    printf("Total Steps: %d\n", totalSteps);
    printf("Total Distance: %.2f km\n", totalDistance);
    printf("Total Calories Burned: %d\n", totalCalories);
}

void saveToFile(const FitnessTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s,%d,%.2f,%d\n", 
                tracker->entries[i].date, tracker->entries[i].steps,
                tracker->entries[i].distance, tracker->entries[i].calories);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

void loadFromFile(FitnessTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous data found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%10[^,],%d,%f,%d\n",
                  tracker->entries[tracker->count].date,
                  &tracker->entries[tracker->count].steps,
                  &tracker->entries[tracker->count].distance,
                  &tracker->entries[tracker->count].calories) == 4) {
        tracker->count++;
    }

    fclose(file);
    printf("Data loaded successfully!\n");
}