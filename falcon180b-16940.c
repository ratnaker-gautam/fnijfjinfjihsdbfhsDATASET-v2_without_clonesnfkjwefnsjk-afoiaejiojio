//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* new_entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(entries[num_entries].entry, new_entry, MAX_ENTRY_LENGTH);
    entries[num_entries].timestamp = now;
    num_entries++;
}

void print_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", entries[i].entry, entries[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    int choice;
    while (1) {
        printf("1. Add entry\n2. Print entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char new_entry[MAX_ENTRY_LENGTH];
            printf("Enter new diary entry:\n");
            scanf("%[^\n]s", new_entry);
            add_entry(new_entry);
            break;
        case 2:
            print_entries();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}