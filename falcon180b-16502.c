//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FITNESS_ENTRIES 100

typedef struct {
    char name[50];
    char activity[50];
    char duration[10];
    char date[20];
} fitnessEntry;

int main() {
    int numEntries = 0;
    fitnessEntry entries[MAX_FITNESS_ENTRIES];

    // Initialize the entries with default values
    for (int i = 0; i < MAX_FITNESS_ENTRIES; i++) {
        strcpy(entries[i].name, "");
        strcpy(entries[i].activity, "");
        strcpy(entries[i].duration, "");
        strcpy(entries[i].date, "");
    }

    // Main loop
    while (1) {
        printf("\nFitness Tracker\n");
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        int choice = 0;
        scanf("%d", &choice);

        switch (choice) {
        case 1: // Add entry
            printf("Enter your name: ");
            scanf("%s", entries[numEntries].name);

            printf("Enter activity: ");
            scanf("%s", entries[numEntries].activity);

            printf("Enter duration (in minutes): ");
            scanf("%s", entries[numEntries].duration);

            printf("Enter date (YYYY-MM-DD): ");
            scanf("%s", entries[numEntries].date);

            numEntries++;
            printf("Entry added!\n");
            break;

        case 2: // View entries
            printf("\nEntries:\n");
            for (int i = 0; i < numEntries; i++) {
                printf("%s - %s - %s - %s\n", entries[i].name, entries[i].activity, entries[i].duration, entries[i].date);
            }
            break;

        case 3: // Exit
            printf("Exiting program...\n");
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}