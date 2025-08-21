//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

// Struct to hold each diary entry
typedef struct {
    char date[20];
    char entry[500];
} DiaryEntry;

void addEntry(DiaryEntry* diary, int numEntries, char* date, char* entry);
void printEntries(DiaryEntry* diary, int numEntries);

int main() {
    DiaryEntry diary[MAX_ENTRIES];
    int numEntries = 0;
    char choice;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the diary with default entries
    for (int i = 0; i < 10; i++) {
        char date[20];
        sprintf(date, "01/01/2022");
        char entry[500];
        sprintf(entry, "Entry %d", i+1);
        addEntry(diary, numEntries, date, entry);
        numEntries++;
    }

    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Add Entry\n");
        printf("2. Print Entries\n");
        printf("3. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            addEntry(diary, numEntries, (char*)malloc(20), (char*)malloc(500));
            numEntries++;
            break;
        case '2':
            printEntries(diary, numEntries);
            break;
        case '3':
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

void addEntry(DiaryEntry* diary, int numEntries, char* date, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    strcpy(diary[numEntries].date, date);
    strcpy(diary[numEntries].entry, entry);
}

void printEntries(DiaryEntry* diary, int numEntries) {
    for (int i = 0; i < numEntries; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}