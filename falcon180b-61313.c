//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int entry_count = 0;

void add_entry(char* new_entry) {
    if (entry_count >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    time_t now = time(NULL);
    strncpy(entries[entry_count].entry, new_entry, MAX_ENTRY_LENGTH);
    entries[entry_count].timestamp = now;
    entry_count++;
}

void display_entries() {
    printf("Entry Timestamp Entry\n");
    for (int i = 0; i < entry_count; i++) {
        printf("%ld %s\n", entries[i].timestamp, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));
    int choice;
    while (1) {
        printf("Digital Diary\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char new_entry[MAX_ENTRY_LENGTH];
                printf("Enter your new entry: ");
                fgets(new_entry, MAX_ENTRY_LENGTH, stdin);
                add_entry(new_entry);
                break;
            case 2:
                display_entries();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}