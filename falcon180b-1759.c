//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[11]; // YYYY-MM-DD format
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

void addEntry(DiaryEntry* diary, int numEntries, char* date, char* entry) {
    if (numEntries >= MAX_ENTRY_LENGTH) {
        printf("Diary is full!\n");
        return;
    }

    strcpy(diary->date, date);
    strcpy(diary->entry, entry);

    numEntries++;
}

void displayEntry(DiaryEntry* diary, int entryNum) {
    printf("Date: %s\n", diary->date);
    printf("Entry: %s\n\n", diary->entry);
}

void displayDiary(DiaryEntry* diary, int numEntries) {
    int i;

    for (i = 0; i < numEntries; i++) {
        displayEntry(diary, i);
    }
}

int main() {
    int choice, numEntries = 0;
    char date[11];
    DiaryEntry diary[MAX_ENTRY_LENGTH];

    srand(time(NULL));

    // Initialize the diary with a random entry
    strcpy(diary[0].date, "2022-01-01");
    strcpy(diary[0].entry, "Today is the first day of the year. I feel excited about what's to come.");
    numEntries = 1;

    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Add entry\n2. Display diary\n3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter your entry: ");
                scanf("%[^\n]", diary[numEntries].entry);
                strcpy(diary[numEntries].date, date);
                numEntries++;
                break;

            case 2:
                displayDiary(diary, numEntries);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid option!\n");
        }
    }

    return 0;
}