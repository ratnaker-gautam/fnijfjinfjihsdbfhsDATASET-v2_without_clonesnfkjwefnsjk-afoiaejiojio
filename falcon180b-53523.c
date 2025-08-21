//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define ENTRY_LENGTH 500

typedef struct {
    char title[ENTRY_LENGTH];
    char content[ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int entryCount = 0;

void addEntry(char* title, char* content) {
    if (entryCount >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[entryCount].title, title, ENTRY_LENGTH);
    strncpy(entries[entryCount].content, content, ENTRY_LENGTH);
    entries[entryCount].timestamp = time(NULL);

    entryCount++;
}

void viewEntries() {
    printf("Viewing entries:\n");
    for (int i = 0; i < entryCount; i++) {
        printf("%s\n%s\n", entries[i].title, entries[i].content);
    }
}

void searchEntries(char* keyword) {
    int count = 0;

    printf("Searching for '%s'...\n", keyword);

    for (int i = 0; i < entryCount; i++) {
        if (strstr(entries[i].title, keyword) || strstr(entries[i].content, keyword)) {
            printf("%s\n%s\n", entries[i].title, entries[i].content);
            count++;
        }
    }

    if (count == 0) {
        printf("No entries found.\n");
    }
}

int main() {
    srand(time(NULL));

    int choice;

    do {
        printf("Welcome to your digital diary!\n");
        printf("1. Add an entry\n2. View all entries\n3. Search for an entry\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char title[ENTRY_LENGTH];
            char content[ENTRY_LENGTH];

            printf("Enter title: ");
            scanf("%s", title);

            printf("Enter content:\n");
            fgets(content, ENTRY_LENGTH, stdin);

            addEntry(title, content);
            break;

        case 2:
            viewEntries();
            break;

        case 3:
            char searchKeyword[ENTRY_LENGTH];

            printf("Enter keyword to search: ");
            scanf("%s", searchKeyword);

            searchEntries(searchKeyword);
            break;

        case 4:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}