//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

// Structure to represent a diary entry
typedef struct {
    char date[11];
    char time[9];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

// Function to add a new entry to the diary
void addEntry(DiaryEntry *diary, int *numEntries) {
    // Get the current date and time
    time_t now = time(NULL);
    strftime(diary[*numEntries].date, sizeof(diary[*numEntries].date), "%Y-%m-%d", localtime(&now));
    strftime(diary[*numEntries].time, sizeof(diary[*numEntries].time), "%H:%M:%S", localtime(&now));

    // Get the entry from the user
    printf("Enter your entry:\n");
    fgets(diary[*numEntries].entry, MAX_ENTRY_LENGTH, stdin);

    // Increment the number of entries
    (*numEntries)++;
}

// Function to print the diary
void printDiary(DiaryEntry *diary, int numEntries) {
    // Print each entry in the diary
    for (int i = 0; i < numEntries; i++) {
        printf("%s %s\n", diary[i].date, diary[i].time);
        printf("%s\n", diary[i].entry);
        printf("\n");
    }
}

// Main function
int main() {
    // Create an array of diary entries
    DiaryEntry diary[MAX_ENTRIES];

    // Initialize the number of entries to 0
    int numEntries = 0;

    // Add some entries to the diary
    addEntry(diary, &numEntries);
    addEntry(diary, &numEntries);
    addEntry(diary, &numEntries);

    // Print the diary
    printDiary(diary, numEntries);

    return 0;
}