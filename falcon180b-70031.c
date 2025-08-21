//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[20];
    char entry[500];
} Entry;

Entry diary[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* newEntry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full, cannot add more entries.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* timeInfo = localtime(&now);
    strftime(diary[numEntries].date, 20, "%m/%d/%Y", timeInfo);

    strcpy(diary[numEntries].entry, newEntry);
    numEntries++;

    printf("Entry added successfully.\n");
}

void viewEntries() {
    if (numEntries == 0) {
        printf("Diary is empty, no entries to view.\n");
        return;
    }

    for (int i = 0; i < numEntries; i++) {
        printf("Date: %s\nEntry:\n%s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char newEntry[500];
                printf("Enter your new entry:\n");
                fgets(newEntry, 500, stdin);
                addEntry(newEntry);
                break;
            case 2:
                viewEntries();
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}