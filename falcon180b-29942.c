//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry diary[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    strcpy(diary[numEntries].date, date);
    strcpy(diary[numEntries].entry, entry);
    numEntries++;
}

void viewEntry(int index) {
    if (index < 0 || index >= numEntries) {
        printf("Invalid entry number.\n");
        return;
    }

    printf("Date: %s\n", diary[index].date);
    printf("Entry:\n%s\n", diary[index].entry);
}

void viewAllEntries() {
    for (int i = 0; i < numEntries; i++) {
        viewEntry(i);
        printf("\n");
    }
}

int main() {
    srand(time(0));

    addEntry("01/01/2022", "Started my digital diary.");
    addEntry("02/01/2022", "Wrote a C program today.");
    addEntry("03/01/2022", "Learned about Claude Shannon.");

    int choice;
    while (1) {
        printf("Digital Diary Menu:\n");
        printf("1. Add entry\n");
        printf("2. View entry\n");
        printf("3. View all entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char date[20];
            printf("Enter date (dd/mm/yyyy): ");
            scanf("%s", date);
            char entry[MAX_ENTRY_LENGTH];
            printf("Enter entry:\n");
            scanf("%[^\n]", entry);
            addEntry(date, entry);
            break;

        case 2:
            int index;
            printf("Enter entry number: ");
            scanf("%d", &index);
            viewEntry(index);
            break;

        case 3:
            viewAllEntries();
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}