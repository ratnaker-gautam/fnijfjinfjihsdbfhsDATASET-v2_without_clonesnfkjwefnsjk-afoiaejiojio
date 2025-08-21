//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

struct Entry {
    char date[20];
    char time[20];
    char content[500];
};

void addEntry(struct Entry entries[], int *numEntries) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(entries[*numEntries].date, 20, "%Y-%m-%d", t);
    strftime(entries[*numEntries].time, 20, "%H:%M:%S", t);
    printf("Enter your diary entry:\n");
    fgets(entries[*numEntries].content, 500, stdin);
    (*numEntries)++;
}

void viewEntry(struct Entry entry) {
    printf("Date: %s\n", entry.date);
    printf("Time: %s\n", entry.time);
    printf("Content:\n%s\n", entry.content);
}

void searchEntry(struct Entry entries[], int numEntries, char keyword[]) {
    printf("Search results:\n");
    for (int i = 0; i < numEntries; i++) {
        if (strstr(entries[i].content, keyword)!= NULL) {
            viewEntry(entries[i]);
        }
    }
}

int main() {
    struct Entry entries[MAX_ENTRIES];
    int numEntries = 0;

    srand(time(NULL));
    int choice;
    do {
        printf("\nDigital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entry\n");
        printf("3. Search entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(entries, &numEntries);
                break;
            case 2:
                printf("Enter the date (YYYY-MM-DD): ");
                scanf("%s", entries[numEntries - 1].date);
                viewEntry(entries[numEntries - 1]);
                break;
            case 3:
                char keyword[100];
                printf("Enter the keyword to search: ");
                scanf("%s", keyword);
                searchEntry(entries, numEntries, keyword);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}