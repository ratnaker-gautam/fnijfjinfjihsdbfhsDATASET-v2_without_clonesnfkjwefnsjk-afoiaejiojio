//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 500

// Struct to hold an entry
typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LEN];
} Entry;

// Struct to hold the diary
typedef struct {
    Entry entries[MAX_ENTRIES];
    int numEntries;
} Diary;

// Function to initialize the diary
void initDiary(Diary* diary) {
    diary->numEntries = 0;
}

// Function to add an entry to the diary
void addEntry(Diary* diary, char* date, char* entry) {
    if (diary->numEntries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    // Copy the date and entry into the diary
    strcpy(diary->entries[diary->numEntries].date, date);
    strcpy(diary->entries[diary->numEntries].entry, entry);

    // Increment the number of entries
    diary->numEntries++;
}

// Function to display all entries in the diary
void displayDiary(Diary* diary) {
    printf("Diary Entries:\n");
    for (int i = 0; i < diary->numEntries; i++) {
        printf("%s - %s\n", diary->entries[i].date, diary->entries[i].entry);
    }
}

// Function to search for an entry in the diary
void searchDiary(Diary* diary, char* keyword) {
    for (int i = 0; i < diary->numEntries; i++) {
        if (strstr(diary->entries[i].entry, keyword)!= NULL) {
            printf("%s - %s\n", diary->entries[i].date, diary->entries[i].entry);
        }
    }
}

int main() {
    Diary diary;
    initDiary(&diary);

    // Add some entries to the diary
    addEntry(&diary, "2022-01-01", "Happy New Year!");
    addEntry(&diary, "2022-01-02", "Went for a walk in the park.");
    addEntry(&diary, "2022-01-03", "Had pizza for dinner.");

    // Display all entries in the diary
    displayDiary(&diary);

    // Search for a keyword in the diary
    searchDiary(&diary, "walk");

    return 0;
}