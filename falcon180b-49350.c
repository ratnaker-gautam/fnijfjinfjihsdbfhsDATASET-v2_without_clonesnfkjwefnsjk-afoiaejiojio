//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 2000

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    printf("Enter your entry:\n");
    fgets(entries[num_entries].entry, MAX_ENTRY_LENGTH, stdin);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Viewing %d entries:\n", num_entries);
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", i+1);
        printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
        printf("Entry:\n%s\n", entries[i].entry);
        printf("\n");
    }
}

void search_entries() {
    char search_term[MAX_ENTRY_LENGTH];

    printf("Enter search term:\n");
    fgets(search_term, MAX_ENTRY_LENGTH, stdin);

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, search_term)!= NULL) {
            printf("Entry %d:\n", i+1);
            printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
            printf("Entry:\n%s\n", entries[i].entry);
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n\n");

    while (1) {
        printf("1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        int choice = rand() % 4;

        switch (choice) {
            case 0:
                add_entry();
                break;
            case 1:
                view_entries();
                break;
            case 2:
                search_entries();
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}