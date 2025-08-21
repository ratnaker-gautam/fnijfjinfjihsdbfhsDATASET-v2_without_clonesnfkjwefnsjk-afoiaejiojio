//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int entryCount = 0;

void addEntry(char* input) {
    if (entryCount == MAX_ENTRIES) {
        printf("Sorry, you have reached the maximum number of entries.\n");
        return;
    }

    strcpy(entries[entryCount].entry, input);
    entries[entryCount].timestamp = time(NULL);
    entryCount++;

    printf("Entry added!\n");
}

void viewEntries() {
    printf("Viewing entries:\n");
    for (int i = 0; i < entryCount; i++) {
        printf("%s - %s\n", entries[i].entry, ctime(&entries[i].timestamp));
    }
}

void searchEntries(char* searchTerm) {
    printf("Searching for '%s':\n", searchTerm);
    for (int i = 0; i < entryCount; i++) {
        if (strstr(entries[i].entry, searchTerm)) {
            printf("%s - %s\n", entries[i].entry, ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    char input[MAX_ENTRY_LENGTH];

    printf("Welcome to the Digital Diary!\n");

    while (1) {
        printf("Enter your entry (up to %d characters):\n", MAX_ENTRY_LENGTH - 1);
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strlen(input) == 0) {
            continue;
        }

        addEntry(input);
    }

    return 0;
}