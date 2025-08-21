//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Cannot add more entries.\n");
        return;
    }

    char title[MAX_ENTRY_LENGTH];
    printf("Enter entry title: ");
    scanf("%s", title);

    char content[MAX_ENTRY_LENGTH];
    printf("Enter entry content: ");
    scanf("%s", content);

    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
    printf("Entry added.\n");
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("Title: %s\n", entries[i].title);
        printf("Content: %s\n", entries[i].content);
        printf("Timestamp: %ld\n\n", entries[i].timestamp);
    }
}

void search_entries(char *keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, keyword) || strstr(entries[i].content, keyword)) {
            printf("Title: %s\n", entries[i].title);
            printf("Content: %s\n", entries[i].content);
            printf("Timestamp: %ld\n\n", entries[i].timestamp);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");
    int choice;
    do {
        printf("\n1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 4);

    return 0;
}