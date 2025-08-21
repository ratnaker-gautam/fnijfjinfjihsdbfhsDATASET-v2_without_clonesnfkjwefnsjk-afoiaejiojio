//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

struct entry {
    char date[20];
    char title[100];
    char content[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", entries[num_entries].date);

    printf("Enter title: ");
    scanf("%s", entries[num_entries].title);

    printf("Enter content:\n");
    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, stdin)!= NULL) {
        strcat(entries[num_entries].content, line);
    }
    strcat(entries[num_entries].content, "\n");

    num_entries++;
}

void view_entries() {
    printf("Date\tTitle\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].date, entries[i].title);
    }
}

void search_entries(char *query) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, query)!= NULL || strstr(entries[i].content, query)!= NULL) {
            printf("%s\t%s\n", entries[i].date, entries[i].title);
        }
    }
}

int main() {
    printf("Welcome to the Digital Diary!\n");
    while (1) {
        printf("\n1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char query[100];
                printf("Enter search query: ");
                scanf("%s", query);
                search_entries(query);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}