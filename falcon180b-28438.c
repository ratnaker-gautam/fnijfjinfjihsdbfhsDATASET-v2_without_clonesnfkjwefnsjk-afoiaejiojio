//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char time[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

void addEntry(Entry* diary, int numEntries, char* date, char* time, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    strcpy(diary[numEntries].date, date);
    strcpy(diary[numEntries].time, time);
    strcpy(diary[numEntries].entry, entry);

    numEntries++;
}

void viewEntries(Entry* diary, int numEntries) {
    printf("Date\tTime\tEntry\n");

    for (int i = 0; i < numEntries; i++) {
        printf("%s\t%s\t%s\n", diary[i].date, diary[i].time, diary[i].entry);
    }
}

int main() {
    srand(time(NULL));

    Entry diary[MAX_ENTRIES];
    int numEntries = 0;

    addEntry(diary, numEntries, "01/01/2022", "10:00:00", "Started using my new digital diary.");
    addEntry(diary, numEntries, "01/02/2022", "15:30:00", "Went for a walk in the park. Saw a peculiar man with a red hat.");
    addEntry(diary, numEntries, "01/03/2022", "20:45:00", "Had dinner at a fancy restaurant. The food was exquisite.");

    int choice;
    while (1) {
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char date[20];
                char time[20];
                char entry[MAX_ENTRY_LENGTH];

                printf("Enter date (dd/mm/yyyy): ");
                scanf("%s", date);

                printf("Enter time (hh:mm:ss): ");
                scanf("%s", time);

                printf("Enter entry: ");
                scanf("%s", entry);

                addEntry(diary, numEntries, date, time, entry);
                break;
            }
            case 2: {
                viewEntries(diary, numEntries);
                break;
            }
            case 3: {
                exit(0);
            }
            default: {
                printf("Invalid choice.\n");
            }
        }
    }

    return 0;
}