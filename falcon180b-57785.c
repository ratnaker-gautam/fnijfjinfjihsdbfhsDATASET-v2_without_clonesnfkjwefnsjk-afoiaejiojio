//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t start_time;
    int duration;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* description) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    entry_t* new_entry = &entries[num_entries];
    strcpy(new_entry->name, name);
    strcpy(new_entry->description, description);
    new_entry->start_time = time(NULL);
    new_entry->duration = 0;

    num_entries++;
}

void display_entries() {
    printf("Name\tDescription\tDuration\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%d seconds\n", entries[i].name, entries[i].description, entries[i].duration);
    }
}

void update_duration() {
    for (int i = 0; i < num_entries; i++) {
        entries[i].duration = difftime(time(NULL), entries[i].start_time);
    }
}

int main() {
    add_entry("Running", "Jogging around the park");
    add_entry("Swimming", "Laps at the pool");
    add_entry("Cycling", "Riding my bike");

    int choice;
    while (1) {
        printf("1. Add Entry\n2. Display Entries\n3. Update Durations\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[MAX_NAME_LENGTH];
                char description[MAX_DESCRIPTION_LENGTH];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter description: ");
                scanf("%s", description);
                add_entry(name, description);
                break;
            case 2:
                display_entries();
                break;
            case 3:
                update_duration();
                display_entries();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}