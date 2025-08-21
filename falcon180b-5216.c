//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

struct entry {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry(char *title, char *content) {
    num_entries++;
    struct entry *new_entry = &entries[num_entries - 1];
    strcpy(new_entry->title, title);
    strcpy(new_entry->content, content);
    new_entry->timestamp = time(NULL);
}

void list_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].title, ctime(&entries[i].timestamp));
    }
}

void search_entries(char *keyword) {
    printf("Search Results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, keyword) || strstr(entries[i].content, keyword)) {
            printf("%s - %s\n", entries[i].title, ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    srand(time(NULL));

    char username[20];
    printf("Enter your name: ");
    scanf("%s", username);

    add_entry("First Entry", "Hello world!");

    int choice;
    do {
        printf("\n%s's Digital Diary\n", username);
        printf("1. Add Entry\n");
        printf("2. List Entries\n");
        printf("3. Search Entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char title[MAX_ENTRY_LENGTH], content[MAX_ENTRY_LENGTH];
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%s", content);
                add_entry(title, content);
                break;
            case 2:
                list_entries();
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
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}