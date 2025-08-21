//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry() {
    if (numEntries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    printf("Enter a title for your entry: ");
    scanf("%s", entries[numEntries].title);

    printf("Enter your entry: ");
    scanf("%s", entries[numEntries].content);

    time_t now = time(NULL);
    entries[numEntries].timestamp = now;

    numEntries++;
    printf("Entry added successfully.\n");
}

void viewEntries() {
    if (numEntries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Diary entries:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s - %s\n", entries[i].title, ctime(&entries[i].timestamp));
    }
}

void searchEntries(char *keyword) {
    if (numEntries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Searching for entries containing '%s':\n", keyword);
    for (int i = 0; i < numEntries; i++) {
        if (strstr(entries[i].content, keyword)!= NULL) {
            printf("%s - %s\n", entries[i].title, ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to your digital diary!\n");
    printf("Please choose an option:\n");
    printf("1. Add an entry\n");
    printf("2. View entries\n");
    printf("3. Search entries\n");
    printf("4. Exit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            addEntry();
            break;
        case 2:
            viewEntries();
            break;
        case 3:
            char keyword[MAX_ENTRY_LENGTH];
            printf("Enter a keyword to search for: ");
            scanf("%s", keyword);
            searchEntries(keyword);
            break;
        case 4:
            printf("Thank you for using your digital diary. Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}