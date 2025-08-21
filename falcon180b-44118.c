//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 512

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

void addEntry(DiaryEntry* diary, int numEntries, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* timeInfo = localtime(&now);
    strftime(diary[numEntries].date, 20, "%Y-%m-%d %H:%M:%S", timeInfo);
    strcpy(diary[numEntries].entry, entry);

    numEntries++;
}

void viewEntry(DiaryEntry* diary, int numEntries, int index) {
    if (index < 0 || index >= numEntries) {
        printf("Invalid entry index.\n");
        return;
    }

    printf("Date: %s\n", diary[index].date);
    printf("Entry: %s\n", diary[index].entry);
}

void deleteEntry(DiaryEntry* diary, int* numEntries, int index) {
    if (index < 0 || index >= *numEntries) {
        printf("Invalid entry index.\n");
        return;
    }

    for (int i = index; i < *numEntries - 1; i++) {
        diary[i] = diary[i + 1];
    }

    (*numEntries)--;
}

void searchEntry(DiaryEntry* diary, int numEntries, char* keyword) {
    for (int i = 0; i < numEntries; i++) {
        if (strstr(diary[i].entry, keyword)!= NULL) {
            printf("Found entry on %s:\n%s\n", diary[i].date, diary[i].entry);
        }
    }
}

int main() {
    DiaryEntry diary[MAX_ENTRIES];
    int numEntries = 0;

    addEntry(diary, numEntries, "Hello, world!");
    addEntry(diary, numEntries, "This is my digital diary.");

    viewEntry(diary, numEntries, 0);
    viewEntry(diary, numEntries, 1);

    deleteEntry(diary, &numEntries, 0);

    viewEntry(diary, numEntries, 0);

    searchEntry(diary, numEntries, "digital");

    return 0;
}