//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int steps;
    float distance; // in kilometers
    float calories; // in calories
} FitnessEntry;

void addEntry(FitnessEntry* entries, int* count);
void displayEntries(const FitnessEntry* entries, int count);
void calculateTotal(const FitnessEntry* entries, int count);
void saveToFile(const FitnessEntry* entries, int count);
void loadFromFile(FitnessEntry* entries, int* count);
void clearEntries(FitnessEntry* entries, int* count);

int main() {
    FitnessEntry entries[MAX_ENTRIES];
    int count = 0;
    int choice;

    loadFromFile(entries, &count);

    do {
        printf("\n--- Fitness Tracker ---\n");
        printf("1. Add New Entry\n");
        printf("2. Display All Entries\n");
        printf("3. Calculate Total Stats\n");
        printf("4. Save to File\n");
        printf("5. Clear All Entries\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                addEntry(entries, &count);
                break;
            case 2:
                displayEntries(entries, count);
                break;
            case 3:
                calculateTotal(entries, count);
                break;
            case 4:
                saveToFile(entries, count);
                break;
            case 5:
                clearEntries(entries, &count);
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}

void addEntry(FitnessEntry* entries, int* count) {
    if (*count < MAX_ENTRIES) {
        printf("Enter your name: ");
        fgets(entries[*count].name, NAME_LENGTH, stdin);
        entries[*count].name[strcspn(entries[*count].name, "\n")] = '\0'; // Remove newline

        printf("Enter number of steps: ");
        scanf("%d", &entries[*count].steps);

        printf("Enter distance (in kilometers): ");
        scanf("%f", &entries[*count].distance);

        printf("Enter calories burned: ");
        scanf("%f", &entries[*count].calories);
        getchar(); // consume newline

        (*count)++;
        printf("Entry added successfully!\n");
    } else {
        printf("Cannot add more entries. Limit reached.\n");
    }
}

void displayEntries(const FitnessEntry* entries, int count) {
    if (count == 0) {
        printf("No entries to display.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Name: %s\n", entries[i].name);
        printf("Steps: %d\n", entries[i].steps);
        printf("Distance: %.2f km\n", entries[i].distance);
        printf("Calories: %.2f cal\n", entries[i].calories);
    }
}

void calculateTotal(const FitnessEntry* entries, int count) {
    if (count == 0) {
        printf("No entries to calculate totals.\n");
        return;
    }
    int totalSteps = 0;
    float totalDistance = 0.0f;
    float totalCalories = 0.0f;

    for (int i = 0; i < count; i++) {
        totalSteps += entries[i].steps;
        totalDistance += entries[i].distance;
        totalCalories += entries[i].calories;
    }

    printf("Total Steps: %d\n", totalSteps);
    printf("Total Distance: %.2f km\n", totalDistance);
    printf("Total Calories: %.2f cal\n", totalCalories);
}

void saveToFile(const FitnessEntry* entries, int count) {
    FILE* file = fopen("fitness_data.txt", "w");
    if (file == NULL) {
        printf("Error saving to file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d,%.2f,%.2f\n", entries[i].name, entries[i].steps, entries[i].distance, entries[i].calories);
    }
    fclose(file);
    printf("Data saved to fitness_data.txt successfully.\n");
}

void loadFromFile(FitnessEntry* entries, int* count) {
    FILE* file = fopen("fitness_data.txt", "r");
    if (file == NULL) {
        printf("No data file found, starting fresh.\n");
        return;
    }
    
    while (fscanf(file, "%49[^,],%d,%f,%f\n", entries[*count].name, &entries[*count].steps, &entries[*count].distance, &entries[*count].calories) == 4) {
        (*count)++;
    }
    fclose(file);
    printf("Data loaded successfully. %d entries found.\n", *count);
}

void clearEntries(FitnessEntry* entries, int* count) {
    *count = 0;
    printf("All entries cleared.\n");
}