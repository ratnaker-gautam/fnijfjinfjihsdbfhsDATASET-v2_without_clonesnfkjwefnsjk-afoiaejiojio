//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11];
    char time[9];
    char entry[1001];
} diary_entry;

void write_entry(diary_entry *entries, int num_entries) {
    int i;
    char date[11], time[9], entry[1001];

    // Prompt user for date and time
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%10s", date);
    printf("Enter time (HH:MM): ");
    scanf("%8s", time);

    // Prompt user for entry
    printf("Enter diary entry: ");
    scanf("%1000s", entry);

    // Add entry to array
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0 && strcmp(entries[i].time, time) == 0) {
            strcpy(entries[i].entry, entry);
            break;
        }
    }
}

void read_entry(diary_entry *entries, int num_entries) {
    int i, j;
    char date[11], time[9];

    // Prompt user for date and time
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%10s", date);
    printf("Enter time (HH:MM): ");
    scanf("%8s", time);

    // Find matching entry
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0 && strcmp(entries[i].time, time) == 0) {
            printf("Diary entry: %s\n", entries[i].entry);
            break;
        }
    }

    // If no matching entry found, create a new one
    if (i == num_entries) {
        printf("No diary entry found. Creating new entry.\n");
        write_entry(entries, num_entries);
    }
}

int main() {
    diary_entry entries[MAX_ENTRIES];
    int num_entries = 0;
    char command;

    // Initialize entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        entries[i].date[0] = '\0';
        entries[i].time[0] = '\0';
        entries[i].entry[0] = '\0';
    }

    // Main loop
    while (1) {
        // Print menu
        printf("Enter 'w' to write a new diary entry, 'r' to read a diary entry, 'q' to quit: ");
        scanf(" %c", &command);

        // Write entry
        if (command == 'w') {
            write_entry(entries, num_entries);
            num_entries++;
        }

        // Read entry
        else if (command == 'r') {
            read_entry(entries, num_entries);
        }

        // Quit
        else if (command == 'q') {
            break;
        }
    }

    return 0;
}