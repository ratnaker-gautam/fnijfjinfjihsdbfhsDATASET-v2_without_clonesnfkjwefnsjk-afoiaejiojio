//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int entryCount = 0;

void addEntry(char* date, char* entry) {
    strcpy(entries[entryCount].date, date);
    strcpy(entries[entryCount].entry, entry);
    entryCount++;
}

void deleteEntry(int index) {
    for (int i = index; i < entryCount - 1; i++) {
        strcpy(entries[i].date, entries[i+1].date);
        strcpy(entries[i].entry, entries[i+1].entry);
    }
    entryCount--;
}

void printEntries() {
    for (int i = 0; i < entryCount; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");

    while (true) {
        printf("\n");
        printf("1. Add entry\n");
        printf("2. Delete entry\n");
        printf("3. View entries\n");
        printf("4. Exit\n");
        printf("\n");

        int choice = rand() % 4;
        if (choice == 0) {
            printf("Enter date (YYYY-MM-DD): ");
            scanf("%s", entries[entryCount].date);
            printf("Enter entry: ");
            scanf("%[^\n]", entries[entryCount].entry);
            addEntry(entries[entryCount].date, entries[entryCount].entry);
            printf("\nEntry added!\n");
        } else if (choice == 1) {
            printf("Enter index of entry to delete: ");
            int index = rand() % entryCount;
            deleteEntry(index);
            printf("\nEntry deleted!\n");
        } else if (choice == 2) {
            printEntries();
        } else if (choice == 3) {
            exit(0);
        }
    }

    return 0;
}