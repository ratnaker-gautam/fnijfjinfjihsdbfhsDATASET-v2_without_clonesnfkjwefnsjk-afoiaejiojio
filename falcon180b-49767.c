//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

int entryCount = 0;
Entry entries[MAX_ENTRIES];

void addEntry(char* date, char* entry) {
    strcpy(entries[entryCount].date, date);
    strcpy(entries[entryCount].entry, entry);
    entryCount++;
}

void displayEntries() {
    printf("Digital Diary\n");
    printf("--------------------\n");
    for (int i = 0; i < entryCount; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    char choice;
    while (1) {
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char date[20];
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter the date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter your entry:\n");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                addEntry(date, entry);
                break;
            case '2':
                displayEntries();
                break;
            case '3':
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}