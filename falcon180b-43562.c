//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000

struct entry {
    char title[100];
    char content[1000];
    time_t timestamp;
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Maximum number of entries reached.\n");
        return;
    }

    printf("Enter entry title: ");
    scanf("%s", entries[num_entries].title);

    printf("Enter entry content: ");
    fgets(entries[num_entries].content, sizeof(entries[num_entries].content), stdin);
    entries[num_entries].content[strcspn(entries[num_entries].content, "\n")] = '\0';

    time_t now = time(NULL);
    entries[num_entries].timestamp = now;

    num_entries++;
    printf("Entry added.\n");
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Title\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].title, ctime(&entries[i].timestamp));
    }
}

void search_entries() {
    char keyword[100];

    printf("Enter search keyword: ");
    scanf("%s", keyword);

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, keyword)!= NULL || strstr(entries[i].content, keyword)!= NULL) {
            printf("Title: %s\n", entries[i].title);
            printf("Content: %s\n", entries[i].content);
            printf("Timestamp: %s\n\n", ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);

    int choice;
    do {
        printf("\nDigital Diary\n");
        printf("1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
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
                search_entries();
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