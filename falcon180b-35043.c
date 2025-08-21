//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct Entry {
    char date[20];
    char time[20];
    char content[500];
};

void addEntry(struct Entry* diary, char* newEntry) {
    int i = 0;
    time_t now = time(NULL);
    struct tm* timeInfo = localtime(&now);

    strftime(diary[i].date, 20, "%Y-%m-%d", timeInfo);
    strftime(diary[i].time, 20, "%H:%M:%S", timeInfo);

    strncpy(diary[i].content, newEntry, 500);

    i++;
    printf("Entry added.\n");
}

void viewEntries(struct Entry* diary) {
    int i = 0;

    while (i < MAX_ENTRIES && diary[i].content[0]!= '\0') {
        printf("Date: %s\nTime: %s\nContent:\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
        i++;
    }
}

void searchEntries(struct Entry* diary, char* keyword) {
    int i = 0;

    while (i < MAX_ENTRIES && diary[i].content[0]!= '\0') {
        if (strstr(diary[i].content, keyword)!= NULL) {
            printf("Date: %s\nTime: %s\nContent:\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
        }
        i++;
    }
}

int main() {
    struct Entry diary[MAX_ENTRIES];
    int choice;
    char newEntry[500];

    srand(time(NULL));
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(diary[i].content, "");
    }

    do {
        printf("Digital Diary\n");
        printf("1. Add Entry\n2. View Entries\n3. Search Entries\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your new entry:\n");
                scanf("%[^\n]", newEntry);
                addEntry(diary, newEntry);
                break;
            case 2:
                viewEntries(diary);
                break;
            case 3:
                printf("Enter keyword to search:\n");
                scanf("%[^\n]", newEntry);
                searchEntries(diary, newEntry);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}