//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry() {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(entries[numEntries].date, 20, "%Y-%m-%d", t);

    printf("Enter your diary entry:\n");
    fgets(entries[numEntries].entry, MAX_ENTRY_LENGTH, stdin);

    numEntries++;
}

void viewEntries() {
    if (numEntries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    printf("Diary entries:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

void searchEntries() {
    if (numEntries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    char keyword[MAX_ENTRY_LENGTH];
    printf("Enter a keyword to search for:\n");
    fgets(keyword, MAX_ENTRY_LENGTH, stdin);

    for (int i = 0; i < numEntries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s: %s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");

    while (1) {
        printf("1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        int choice = rand() % 4;

        switch (choice) {
        case 0:
            addEntry();
            break;
        case 1:
            viewEntries();
            break;
        case 2:
            searchEntries();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}