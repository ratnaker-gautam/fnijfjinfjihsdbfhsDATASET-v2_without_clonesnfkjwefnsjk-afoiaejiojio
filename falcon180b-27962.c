//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: interoperable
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

void add_entry(Entry* diary, int num_entries, char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary full.\n");
        return;
    }

    strncpy(diary[num_entries].title, title, MAX_ENTRY_LENGTH);
    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH);
    diary[num_entries].length = strlen(diary[num_entries].content);
    diary[num_entries].timestamp = time(NULL);

    num_entries++;
}

void view_entry(Entry entry) {
    printf("Title: %s\n", entry.title);
    printf("Content:\n%s\n", entry.content);
    printf("Length: %d\n", entry.length);
    printf("Timestamp: %s\n\n", ctime(&entry.timestamp));
}

void view_diary(Entry* diary, int num_entries) {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    printf("Diary:\n");
    for (int i = 0; i < num_entries; i++) {
        view_entry(diary[i]);
    }
}

int main() {
    Entry diary[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("1. Add entry\n2. View diary\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char title[MAX_ENTRY_LENGTH];
                char content[MAX_ENTRY_LENGTH];

                printf("Title: ");
                scanf("%s", title);

                printf("Content:\n");
                fgets(content, MAX_ENTRY_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0';

                add_entry(diary, num_entries, title, content);
                num_entries++;
                break;
            }
            case 2: {
                view_diary(diary, num_entries);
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