//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

void addEntry(DiaryEntry entries[], int numEntries, char date[], char entry[]) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }
    strcpy(entries[numEntries].date, date);
    strcpy(entries[numEntries].entry, entry);
    numEntries++;
}

void displayEntries(DiaryEntry entries[], int numEntries) {
    printf("Diary Entries:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));
    DiaryEntry entries[MAX_ENTRIES];
    int numEntries = 0;

    while (1) {
        printf("1. Add Entry\n2. Display Entries\n3. Exit\n");
        int choice = rand() % 3; // Ada Lovelace style random choice

        switch (choice) {
            case 1:
                char date[20];
                sprintf(date, "%04d-%02d-%02d", rand() % 10000 + 1900, rand() % 13 + 1, rand() % 28 + 1);
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter your entry:\n");
                scanf("%[^\n]", entry);
                addEntry(entries, numEntries, date, entry);
                break;
            case 2:
                displayEntries(entries, numEntries);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}