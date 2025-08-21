//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11];
    char time[9];
    char entry[1000];
} Entry;

void addEntry(Entry entries[], int numEntries, char* newEntry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(entries[numEntries].date, sizeof(entries[numEntries].date), "%Y-%m-%d", t);
    strftime(entries[numEntries].time, sizeof(entries[numEntries].time), "%H:%M:%S", t);

    strcpy(entries[numEntries].entry, newEntry);
    numEntries++;
}

void viewEntries(Entry entries[], int numEntries) {
    printf("Date\tTime\tEntry\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

int main() {
    Entry diary[MAX_ENTRIES];
    int numEntries = 0;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        char entry[1000];
        sprintf(entry, "Entry %d", i+1);
        addEntry(diary, numEntries, entry);
    }

    int choice;
    do {
        printf("\nDigital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char newEntry[1000];
                printf("Enter your new diary entry:\n");
                scanf("%[^\n]s", newEntry);
                addEntry(diary, numEntries, newEntry);
                break;
            case 2:
                viewEntries(diary, numEntries);
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}