//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    int length;
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Sorry, diary is full!\n");
        return;
    }

    strncpy(entries[num_entries].title, title, MAX_ENTRY_LENGTH);
    strncpy(entries[num_entries].content, content, MAX_ENTRY_LENGTH);
    entries[num_entries].length = strlen(entries[num_entries].content);
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void view_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n%s\n", entries[i].title, entries[i].content);
    }
}

void search_entries(char* keyword) {
    printf("Search Results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, keyword)) {
            printf("%s\n%s\n", entries[i].title, entries[i].content);
        }
    }
}

int main() {
    char choice;
    do {
        printf("\nDigital Diary\n");
        printf("1. Add Entry\n2. View Entries\n3. Search Entries\n4. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char title[MAX_ENTRY_LENGTH], content[MAX_ENTRY_LENGTH];
                printf("Title: ");
                scanf("%s", title);
                printf("Content: ");
                scanf("%[^\n]s", content);
                add_entry(title, content);
                break;
            case '2':
                view_entries();
                break;
            case '3':
                char keyword[MAX_ENTRY_LENGTH];
                printf("Keyword: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case '4':
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= '4');

    return 0;
}