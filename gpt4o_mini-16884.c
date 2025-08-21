//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11]; // YYYY-MM-DD
    float distance; // in kilometers
    int calories; // burned calories
    int steps; // number of steps taken
} FitnessEntry;

typedef struct {
    FitnessEntry entries[MAX_ENTRIES];
    int count;
} FitnessTracker;

void addEntry(FitnessTracker* tracker) {
    if(tracker->count >= MAX_ENTRIES) {
        printf("Error: Maximum entries reached.\n");
        return;
    }
    
    FitnessEntry entry;
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", entry.date);
    printf("Enter distance (in km): ");
    scanf("%f", &entry.distance);
    printf("Enter calories burned: ");
    scanf("%d", &entry.calories);
    printf("Enter steps taken: ");
    scanf("%d", &entry.steps);
    
    tracker->entries[tracker->count] = entry;
    tracker->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(const FitnessTracker* tracker) {
    if(tracker->count == 0) {
        printf("No entries to display.\n");
        return;
    }
    
    printf("\nFitness Tracker Entries:\n");
    printf("--------------------------------------------------------------\n");
    printf("| %-11s | %-10s | %-10s | %-10s | %-10s |\n", "Date", "Distance", "Calories", "Steps", "Entry No.");
    printf("--------------------------------------------------------------\n");
    
    for(int i = 0; i < tracker->count; i++) {
        FitnessEntry entry = tracker->entries[i];
        printf("| %-11s | %-10.2f | %-10d | %-10d | %-10d |\n", 
                entry.date, entry.distance, entry.calories, entry.steps, i + 1);
    }
    printf("--------------------------------------------------------------\n");
}

void calculateStats(const FitnessTracker* tracker) {
    if(tracker->count == 0) {
        printf("No entries to calculate stats.\n");
        return;
    }
    
    float totalDistance = 0.0;
    int totalCalories = 0;
    int totalSteps = 0;

    for(int i = 0; i < tracker->count; i++) {
        totalDistance += tracker->entries[i].distance;
        totalCalories += tracker->entries[i].calories;
        totalSteps += tracker->entries[i].steps;
    }

    printf("\nTotal Distance: %.2f km\n", totalDistance);
    printf("Total Calories Burned: %d cal\n", totalCalories);
    printf("Total Steps: %d steps\n", totalSteps);
    printf("Average Distance: %.2f km\n", totalDistance / tracker->count);
    printf("Average Calories: %.2f cal\n", (float)totalCalories / tracker->count);
    printf("Average Steps: %.2f steps\n", (float)totalSteps / tracker->count);
}

void saveToFile(const FitnessTracker* tracker, const char* filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for(int i = 0; i < tracker->count; i++) {
        FitnessEntry entry = tracker->entries[i];
        fprintf(file, "%s,%.2f,%d,%d\n", entry.date, entry.distance, entry.calories, entry.steps);
    }
    
    fclose(file);
    printf("Data saved successfully to %s\n", filename);
}

void loadFromFile(FitnessTracker* tracker, const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    
    tracker->count = 0;
    while (tracker->count < MAX_ENTRIES && 
           fscanf(file, "%10[^,],%f,%d,%d\n", tracker->entries[tracker->count].date,
           &tracker->entries[tracker->count].distance,
           &tracker->entries[tracker->count].calories,
           &tracker->entries[tracker->count].steps) == 4) {
        tracker->count++;
    }
    
    fclose(file);
    printf("Data loaded successfully from %s\n", filename);
}

int main() {
    FitnessTracker tracker;
    tracker.count = 0;
    int choice;
    
    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Calculate Stats\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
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
                loadFromFile(&tracker, "fitness_data.txt");
                break;
            case 6:
                printf("Exiting the program. Have a great day!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}