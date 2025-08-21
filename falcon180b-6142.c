//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

struct entry {
    char date[11];
    int steps;
    int distance;
    int calories;
};

void add_entry(struct entry* entries, int num_entries, char date[], int steps, int distance, int calories) {
    if (num_entries == MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    entries[num_entries].steps = steps;
    entries[num_entries].distance = distance;
    entries[num_entries].calories = calories;

    num_entries++;
}

void display_entries(struct entry* entries, int num_entries) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Date | Steps | Distance | Calories\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s | %d | %d | %d\n", entries[i].date, entries[i].steps, entries[i].distance, entries[i].calories);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    char date[11];
    printf("Enter date in YYYY-MM-DD format: ");
    scanf("%s", date);

    while (1) {
        printf("1. Add entry\n2. Display entries\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int steps, distance, calories;
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                printf("Enter distance in meters: ");
                scanf("%d", &distance);
                printf("Enter calories burned: ");
                scanf("%d", &calories);
                add_entry(entries, num_entries, date, steps, distance, calories);
                break;
            case 2:
                display_entries(entries, num_entries);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}