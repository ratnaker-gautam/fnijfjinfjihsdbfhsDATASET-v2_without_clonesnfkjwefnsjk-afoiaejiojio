//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int steps;
    float distance; // distance in kilometers
    float calories; // calories burned
} FitnessEntry;

typedef struct {
    FitnessEntry entries[MAX_ENTRIES];
    int entryCount;
} FitnessTracker;

void initializeTracker(FitnessTracker *tracker) {
    tracker->entryCount = 0;
}

void addEntry(FitnessTracker *tracker, const char *name, int steps, float distance, float calories) {
    if (tracker->entryCount >= MAX_ENTRIES) {
        printf("Cannot add more entries, limit reached!\n");
        return;
    }
    strcpy(tracker->entries[tracker->entryCount].name, name);
    tracker->entries[tracker->entryCount].steps = steps;
    tracker->entries[tracker->entryCount].distance = distance;
    tracker->entries[tracker->entryCount].calories = calories;
    tracker->entryCount++;
    printf("Entry added for %s!\n", name);
}

void displayEntries(FitnessTracker *tracker) {
    printf("\n--- Fitness Tracker Entries ---\n");
    for (int i = 0; i < tracker->entryCount; i++) {
        printf("Entry %d: %s - Steps: %d, Distance: %.2f km, Calories: %.2f kcal\n",
               i + 1,
               tracker->entries[i].name,
               tracker->entries[i].steps,
               tracker->entries[i].distance,
               tracker->entries[i].calories);
    }
}

void calculateTotals(FitnessTracker *tracker, int *totalSteps, float *totalDistance, float *totalCalories) {
    *totalSteps = 0;
    *totalDistance = 0.0;
    *totalCalories = 0.0;

    for (int i = 0; i < tracker->entryCount; i++) {
        *totalSteps += tracker->entries[i].steps;
        *totalDistance += tracker->entries[i].distance;
        *totalCalories += tracker->entries[i].calories;
    }
}

void viewTotals(FitnessTracker *tracker) {
    int totalSteps;
    float totalDistance, totalCalories;
    calculateTotals(tracker, &totalSteps, &totalDistance, &totalCalories);
    
    printf("\n--- Total Fitness Data ---\n");
    printf("Total Steps: %d\n", totalSteps);
    printf("Total Distance: %.2f km\n", totalDistance);
    printf("Total Calories Burned: %.2f kcal\n", totalCalories);
}

void saveDataToFile(FitnessTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    
    for (int i = 0; i < tracker->entryCount; i++) {
        fprintf(file, "%s,%d,%.2f,%.2f\n", tracker->entries[i].name,
                tracker->entries[i].steps,
                tracker->entries[i].distance,
                tracker->entries[i].calories);
    }
    
    fclose(file);
    printf("Data saved to %s\n", filename);
}

void loadDataFromFile(FitnessTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        return;
    }
    
    while (fscanf(file, "%49[^,],%d,%f,%f\n", 
                  tracker->entries[tracker->entryCount].name,
                  &tracker->entries[tracker->entryCount].steps,
                  &tracker->entries[tracker->entryCount].distance,
                  &tracker->entries[tracker->entryCount].calories) == 4) {
        tracker->entryCount++;
        if (tracker->entryCount >= MAX_ENTRIES) break;
    }
    
    fclose(file);
    printf("Data loaded from %s\n", filename);
}

int main() {
    FitnessTracker tracker;
    initializeTracker(&tracker);
    int choice;
    
    do {
        printf("\n--- Fitness Tracker Menu ---\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. View Totals\n");
        printf("4. Save Data to File\n");
        printf("5. Load Data from File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            char name[MAX_NAME_LENGTH];
            int steps;
            float distance, calories;
            printf("Enter your name: ");
            scanf("%s", name);
            printf("Enter steps: ");
            scanf("%d", &steps);
            printf("Enter distance (km): ");
            scanf("%f", &distance);
            printf("Enter calories burned: ");
            scanf("%f", &calories);
            addEntry(&tracker, name, steps, distance, calories);
        } else if (choice == 2) {
            displayEntries(&tracker);
        } else if (choice == 3) {
            viewTotals(&tracker);
        } else if (choice == 4) {
            saveDataToFile(&tracker, "fitness_data.txt");
        } else if (choice == 5) {
            loadDataFromFile(&tracker, "fitness_data.txt");
        }
        
    } while (choice != 6);
    
    printf("Exiting the program. Stay fit!\n");
    return 0;
}