//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11]; // Format: YYYY-MM-DD
    int steps;
    float distance; // in kilometers
    int active_minutes;
    int calories;
} FitnessEntry;

void addEntry(FitnessEntry entries[], int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Maximum entries reached!\n");
        return;
    }

    FitnessEntry newEntry;
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", newEntry.date);
    printf("Enter steps: ");
    scanf("%d", &newEntry.steps);
    printf("Enter distance (km): ");
    scanf("%f", &newEntry.distance);
    printf("Enter active minutes: ");
    scanf("%d", &newEntry.active_minutes);
    printf("Enter calories burned: ");
    scanf("%d", &newEntry.calories);

    entries[*count] = newEntry;
    (*count)++;
    printf("Entry added successfully!\n");
}

void viewEntries(FitnessEntry entries[], int count) {
    if (count == 0) {
        printf("No entries to display.\n");
        return;
    }

    printf("\nDate        | Steps | Distance | Active Minutes | Calories\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s | %d    | %.2f    | %d             | %d\n", 
                entries[i].date, 
                entries[i].steps, 
                entries[i].distance, 
                entries[i].active_minutes, 
                entries[i].calories);
    }
}

void calculateAverage(FitnessEntry entries[], int count) {
    if (count == 0) {
        printf("No entries to calculate averages.\n");
        return;
    }

    int total_steps = 0;
    float total_distance = 0.0;
    int total_active_minutes = 0;
    int total_calories = 0;

    for (int i = 0; i < count; i++) {
        total_steps += entries[i].steps;
        total_distance += entries[i].distance;
        total_active_minutes += entries[i].active_minutes;
        total_calories += entries[i].calories;
    }

    printf("\nAverage Steps: %.2f\n", (float)total_steps / count);
    printf("Average Distance: %.2f km\n", total_distance / count);
    printf("Average Active Minutes: %.2f\n", (float)total_active_minutes / count);
    printf("Average Calories Burned: %.2f\n", (float)total_calories / count);
}

void saveEntries(FitnessEntry entries[], int count) {
    FILE *file = fopen("fitness_data.txt", "w");
    if (!file) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d,%.2f,%d,%d\n", 
                entries[i].date, 
                entries[i].steps, 
                entries[i].distance, 
                entries[i].active_minutes, 
                entries[i].calories);
    }

    fclose(file);
    printf("Entries saved to fitness_data.txt\n");
}

void loadEntries(FitnessEntry entries[], int *count) {
    FILE *file = fopen("fitness_data.txt", "r");
    if (!file) {
        printf("No saved data found.\n");
        return;
    }

    while (fscanf(file, "%10[^,],%d,%f,%d,%d\n", 
                  entries[*count].date, 
                  &entries[*count].steps, 
                  &entries[*count].distance, 
                  &entries[*count].active_minutes, 
                  &entries[*count].calories) != EOF) {
        (*count)++;
    }

    fclose(file);
    printf("%d entries loaded.\n", *count);
}

int main() {
    FitnessEntry entries[MAX_ENTRIES];
    int entry_count = 0;
    int choice;

    loadEntries(entries, &entry_count);

    do {
        printf("\n===== Fitness Tracker Menu =====\n");
        printf("1. Add Fitness Entry\n");
        printf("2. View Fitness Entries\n");
        printf("3. Calculate Averages\n");
        printf("4. Save Fitness Entries\n");
        printf("5. Load Fitness Entries\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(entries, &entry_count);
                break;
            case 2:
                viewEntries(entries, entry_count);
                break;
            case 3:
                calculateAverage(entries, entry_count);
                break;
            case 4:
                saveEntries(entries, entry_count);
                break;
            case 5:
                loadEntries(entries, &entry_count);
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}