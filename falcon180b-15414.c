//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char name[MAX_ENTRY_LENGTH];
    int duration;
    int calories_burned;
} entry_t;

void add_entry(entry_t entries[], int num_entries, char* name, int duration, int calories_burned) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Cannot add more entries. Maximum limit reached.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    entries[num_entries].duration = duration;
    entries[num_entries].calories_burned = calories_burned;

    num_entries++;
}

void display_entries(entry_t entries[], int num_entries) {
    printf("Name\t\tDuration\tCalories Burned\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t\t%d\t\t%d\n", entries[i].name, entries[i].duration, entries[i].calories_burned);
    }
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    char choice;
    do {
        printf("\nFitness Tracker\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char name[MAX_ENTRY_LENGTH];
            int duration, calories_burned;
            printf("Enter name of the exercise: ");
            scanf("%s", name);
            printf("Enter duration in minutes: ");
            scanf("%d", &duration);
            printf("Enter calories burned: ");
            scanf("%d", &calories_burned);

            add_entry(entries, num_entries, name, duration, calories_burned);
            break;

        case '2':
            display_entries(entries, num_entries);
            break;

        case '3':
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= '3');

    return 0;
}