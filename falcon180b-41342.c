//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[20];
    char time[20];
    char entry[200];
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    strftime(diary[num_entries].date, 20, "%d/%m/%Y", t);
    strftime(diary[num_entries].time, 20, "%H:%M:%S", t);

    printf("Enter your diary entry:\n");
    fgets(diary[num_entries].entry, 200, stdin);

    num_entries++;
    printf("Entry added successfully.\n");
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].entry);
    }
}

void search_entries(char *keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Search Results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].entry, keyword)!= NULL) {
            printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to Sherlock Holmes' Digital Diary\n");

    while (1) {
        printf("\n1. Add Entry\n2. View Entries\n3. Search Entries\n4. Exit\n");
        int choice = rand() % 4;

        switch (choice) {
            case 0:
                add_entry();
                break;
            case 1:
                view_entries();
                break;
            case 2:
                char keyword[50];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}