//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* input) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    entry_t* new_entry = &entries[num_entries];
    strncpy(new_entry->entry, input, MAX_ENTRY_LENGTH);
    new_entry->entry[MAX_ENTRY_LENGTH - 1] = '\0';
    new_entry->timestamp = time(NULL);

    num_entries++;
    printf("Entry added successfully.\n");
}

void display_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Entry\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s", entries[i].entry, ctime(&entries[i].timestamp));
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");
    printf("Press enter to add an entry.\n");

    while (1) {
        char input[MAX_ENTRY_LENGTH];
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        add_entry(input);

        if (num_entries >= 3) {
            printf("\nPrevious entries:\n");
            display_entries();
        }

        printf("\nPress enter to continue.\n");
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
    }

    return 0;
}