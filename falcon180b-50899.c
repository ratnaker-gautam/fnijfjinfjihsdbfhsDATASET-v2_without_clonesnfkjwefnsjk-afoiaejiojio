//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry diary[MAX_ENTRIES];
int numEntries = 0;

void addEntry() {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    char date[20];
    time_t now = time(NULL);
    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));

    printf("Enter your entry for %s:\n", date);
    char entry[MAX_ENTRY_LENGTH];
    fgets(entry, MAX_ENTRY_LENGTH, stdin);

    strcpy(diary[numEntries].date, date);
    strcpy(diary[numEntries].entry, entry);

    numEntries++;

    printf("Entry added successfully!\n");
}

void viewEntries() {
    if (numEntries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    printf("Viewing entries:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s:\n%s\n", diary[i].date, diary[i].entry);
    }
}

void searchEntries() {
    if (numEntries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    char keyword[MAX_ENTRY_LENGTH];
    printf("Enter a keyword to search for:\n");
    fgets(keyword, MAX_ENTRY_LENGTH, stdin);

    for (int i = 0; i < numEntries; i++) {
        if (strstr(diary[i].entry, keyword)!= NULL) {
            printf("%s:\n%s\n", diary[i].date, diary[i].entry);
        }
    }
}

int main() {
    printf("Welcome to your digital diary!\n\n");

    while (1) {
        printf("What would you like to do?\n1. Add an entry\n2. View entries\n3. Search entries\n4. Quit\n");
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
                searchEntries();
                break;
            case 4:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}