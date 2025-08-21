//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    strcpy(entries[numEntries].date, date);
    strcpy(entries[numEntries].entry, entry);
    numEntries++;
}

void printEntry(int index) {
    printf("Date: %s\nEntry:\n%s\n", entries[index].date, entries[index].entry);
}

void printAllEntries() {
    for(int i = 0; i < numEntries; i++) {
        printEntry(i);
    }
}

void searchEntry(char* keyword) {
    for(int i = 0; i < numEntries; i++) {
        if(strstr(entries[i].entry, keyword)!= NULL) {
            printEntry(i);
        }
    }
}

int main() {
    addEntry("01/01/2021", "Happy New Year!");
    addEntry("02/14/2021", "Happy Valentine's Day!");
    addEntry("03/17/2021", "Happy St. Patrick's Day!");

    printAllEntries();

    searchEntry("Happy");

    return 0;
}