//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 500

struct entry {
    char title[MAX_ENTRY_LEN];
    char content[MAX_ENTRY_LEN];
    time_t timestamp;
};

void add_entry(struct entry* diary, int num_entries, char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    strcpy(diary[num_entries].title, title);
    strcpy(diary[num_entries].content, content);
    diary[num_entries].timestamp = time(NULL);
    num_entries++;
}

void view_entry(struct entry entry) {
    printf("Title: %s\n", entry.title);
    printf("Content: %s\n", entry.content);
    printf("Timestamp: %s\n\n", ctime(&entry.timestamp));
}

void search_entries(struct entry* diary, int num_entries, char* keyword) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strstr(diary[i].title, keyword) || strstr(diary[i].content, keyword)) {
            view_entry(diary[i]);
        }
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char title[MAX_ENTRY_LEN], content[MAX_ENTRY_LEN];
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%s", content);
                add_entry(diary, num_entries, title, content);
                break;
            case 2:
                if (num_entries == 0) {
                    printf("Diary is empty!\n");
                } else {
                    int i;
                    for (i = 0; i < num_entries; i++) {
                        view_entry(diary[i]);
                    }
                }
                break;
            case 3:
                char keyword[MAX_ENTRY_LEN];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(diary, num_entries, keyword);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}