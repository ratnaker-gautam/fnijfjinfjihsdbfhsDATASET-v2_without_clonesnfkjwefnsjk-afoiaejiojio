//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry() {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        exit(1);
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(entries[numEntries].date, 20, "%d-%m-%Y", t);

    printf("Write your entry:\n");
    fgets(entries[numEntries].entry, MAX_ENTRY_LENGTH, stdin);
    numEntries++;
}

void viewEntry(int index) {
    if (index < 0 || index >= numEntries) {
        printf("Entry not found.\n");
        exit(1);
    }

    printf("Date: %s\n", entries[index].date);
    printf("Entry:\n");
    printf("%s", entries[index].entry);
}

void searchEntry(char *keyword) {
    int found = 0;
    for (int i = 0; i < numEntries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            viewEntry(i);
            found = 1;
        }
    }

    if (!found) {
        printf("No entries found.\n");
    }
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Welcome to the Digital Diary!\n");
        printf("1. Add entry\n");
        printf("2. View entry\n");
        printf("3. Search entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry();
                break;
            case 2:
                printf("Enter entry index: ");
                int index;
                scanf("%d", &index);
                viewEntry(index);
                break;
            case 3:
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                searchEntry(keyword);
                break;
            case 4:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}