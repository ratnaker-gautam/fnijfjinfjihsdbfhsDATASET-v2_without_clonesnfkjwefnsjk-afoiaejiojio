//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 50
#define MAX_ENTRY_LENGTH 500

typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* input) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    strcpy(entries[numEntries].entry, input);
    entries[numEntries].timestamp = now;
    numEntries++;
}

void printEntries() {
    if (numEntries == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < numEntries; i++) {
        printf("%s (%ld)\n", entries[i].entry, entries[i].timestamp);
    }
}

int main() {
    printf("Welcome to the Digital Diary!\n");

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("Enter your thoughts: ");
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        addEntry(input);
    }

    return 0;
}