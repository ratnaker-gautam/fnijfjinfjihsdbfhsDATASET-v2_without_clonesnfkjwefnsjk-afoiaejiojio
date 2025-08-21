//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[30];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[numEntries].date, date);
    strcpy(entries[numEntries].entry, entry);

    numEntries++;
}

void displayEntries() {
    printf("Digital Diary\n");

    if (numEntries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("\nDate\tEntry\n");

    for (int i = 0; i < numEntries; i++) {
        printf("%s\t%s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    addEntry("01/01/2022", "Happy New Year!");
    addEntry("02/14/2022", "Happy Valentine's Day!");
    addEntry("03/17/2022", "Happy St. Patrick's Day!");

    displayEntries();

    return 0;
}