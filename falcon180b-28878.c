//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    strcpy(entries[numEntries].date, date);
    strcpy(entries[numEntries].entry, entry);
    numEntries++;
}

void viewEntry(int index) {
    if (index < 0 || index >= numEntries) {
        printf("Invalid entry.\n");
        return;
    }

    printf("Date: %s\n", entries[index].date);
    printf("Entry:\n%s\n", entries[index].entry);
}

void viewAllEntries() {
    if (numEntries == 0) {
        printf("No entries yet.\n");
        return;
    }

    for (int i = 0; i < numEntries; i++) {
        viewEntry(i);
    }
}

int main() {
    srand(time(NULL));

    addEntry("01/01/2100", "The world as we knew it is gone. All that remains are ruins and memories.");
    addEntry("02/14/2100", "I found an old diary in the rubble today. It's strange to think someone else lived through this.");
    addEntry("03/07/2100", "I've been scavenging for supplies. Food and water are scarce.");
    addEntry("04/20/2100", "I met another survivor today. His name is Jack. We decided to travel together.");
    addEntry("05/01/2100", "Jack and I found a small community of survivors. They welcomed us with open arms.");

    while (1) {
        printf("Diary Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View All Entries\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                {
                    char date[20];
                    printf("Enter date (dd/mm/yyyy): ");
                    scanf("%s", date);

                    char entry[MAX_ENTRY_LENGTH];
                    printf("Enter entry:\n");
                    scanf("%[^\n]", entry);

                    addEntry(date, entry);
                    break;
                }
            case 2:
                viewAllEntries();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}