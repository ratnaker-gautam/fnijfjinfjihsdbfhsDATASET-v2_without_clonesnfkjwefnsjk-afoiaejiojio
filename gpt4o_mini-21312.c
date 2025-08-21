//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char userName[MAX_NAME_LENGTH];
    int steps;
    float distance; // in kilometers
    int caloriesBurned;
    time_t date; // saving the date of the entry
} FitnessEntry;

// Function to create a new fitness entry
void createEntry(FitnessEntry *entry) {
    printf("Enter your name: ");
    fgets(entry->userName, MAX_NAME_LENGTH, stdin);
    entry->userName[strcspn(entry->userName, "\n")] = '\0'; // Remove newline

    printf("Enter steps taken today: ");
    scanf("%d", &entry->steps);
    
    printf("Enter distance travelled in km: ");
    scanf("%f", &entry->distance);
    
    printf("Enter calories burned: ");
    scanf("%d", &entry->caloriesBurned);
    
    entry->date = time(NULL); // Set the current time as date of the entry
    
    // Clear input buffer
    while (getchar() != '\n'); 
}

// Function to display a single fitness entry
void displayEntry(FitnessEntry entry) {
    struct tm *dateInfo = localtime(&entry.date);
    printf("Date: %02d-%02d-%d\n", dateInfo->tm_mday, dateInfo->tm_mon + 1, dateInfo->tm_year + 1900);
    printf("User: %s\n", entry.userName);
    printf("Steps: %d\n", entry.steps);
    printf("Distance: %.2f km\n", entry.distance);
    printf("Calories Burned: %d\n\n", entry.caloriesBurned);
}

// Function to display all fitness entries
void displayEntries(FitnessEntry entries[], int count) {
    printf("Fitness Tracker Entries:\n\n");
    for (int i = 0; i < count; i++) {
        printf("Entry %d:\n", i + 1);
        displayEntry(entries[i]);
    }
}

// Function to save entries to a file
void saveEntries(FitnessEntry entries[], int count) {
    FILE *file = fopen("fitness_entries.txt", "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d,%.2f,%d,%ld\n", entries[i].userName, entries[i].steps, 
                entries[i].distance, entries[i].caloriesBurned, (long)entries[i].date);
    }
    
    fclose(file);
    printf("Entries saved to fitness_entries.txt\n");
}

// Function to load entries from a file
int loadEntries(FitnessEntry entries[]) {
    FILE *file = fopen("fitness_entries.txt", "r");
    if (!file) {
        printf("No previous entries found or could not open file.\n");
        return 0; // return 0 if file does not exist
    }
    
    int count = 0;
    while (fscanf(file, "%49[^,],%d,%f,%d,%ld\n", entries[count].userName, 
           &entries[count].steps, &entries[count].distance, 
           &entries[count].caloriesBurned, &entries[count].date) != EOF) {
        count++;
    }
    
    fclose(file);
    return count; // return number of entries read
}

int main() {
    FitnessEntry entries[MAX_ENTRIES];
    int entryCount = loadEntries(entries);
    
    int choice;
    do {
        printf("Fitness Tracker Menu:\n");
        printf("1. Add new entry\n");
        printf("2. View all entries\n");
        printf("3. Save entries to file\n");
        printf("4. Load entries from file\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        // Clear the input buffer
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                if (entryCount < MAX_ENTRIES) {
                    createEntry(&entries[entryCount]);
                    entryCount++;
                    printf("Entry added successfully!\n");
                } else {
                    printf("You have reached the maximum number of entries.\n");
                }
                break;
            case 2:
                if (entryCount > 0) {
                    displayEntries(entries, entryCount);
                } else {
                    printf("No entries to display.\n");
                }
                break;
            case 3:
                saveEntries(entries, entryCount);
                break;
            case 4:
                entryCount = loadEntries(entries);
                printf("%d entries loaded.\n", entryCount);
                break;
            case 5:
                printf("Exiting Fitness Tracker. Have a great day!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}