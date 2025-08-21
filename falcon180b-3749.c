//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_SIZE 1000

// Entry structure
typedef struct {
    char date[10];
    char content[MAX_ENTRY_SIZE];
} Entry;

// Function to add an entry to the diary
void addEntry(Entry* diary, int numEntries, char* date, char* content) {
    // Check if the diary is full
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    // Add the entry to the diary
    strcpy(diary[numEntries].date, date);
    strcpy(diary[numEntries].content, content);
    numEntries++;
}

// Function to display the diary
void displayDiary(Entry* diary, int numEntries) {
    printf("Diary:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].content);
    }
}

// Function to search for an entry in the diary
int searchDiary(Entry* diary, int numEntries, char* date) {
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Entry diary[MAX_ENTRIES];
    int numEntries = 0;

    // Add an entry
    addEntry(diary, numEntries, "2022-01-01", "Happy New Year!");
    numEntries++;

    // Add another entry
    addEntry(diary, numEntries, "2022-01-02", "Back to work... sigh.");
    numEntries++;

    // Display the diary
    displayDiary(diary, numEntries);

    // Search for an entry
    int index = searchDiary(diary, numEntries, "2022-01-01");
    if (index!= -1) {
        printf("Found entry: %s - %s\n", diary[index].date, diary[index].content);
    } else {
        printf("Entry not found.\n");
    }

    return 0;
}