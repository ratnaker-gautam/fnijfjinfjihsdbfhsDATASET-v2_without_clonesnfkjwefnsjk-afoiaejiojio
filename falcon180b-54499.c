//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    int length;
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Maximum number of entries reached.\n");
        return;
    }

    printf("Enter title: ");
    scanf("%s", entries[num_entries].title);

    printf("Enter content: ");
    fgets(entries[num_entries].content, MAX_ENTRY_LENGTH, stdin);
    entries[num_entries].length = strlen(entries[num_entries].content);
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void view_entries() {
    printf("Showing %d entries:\n", num_entries);

    for (int i = 0; i < num_entries; i++) {
        printf("%s\n%s\n", entries[i].title, entries[i].content);
    }
}

void search_entries() {
    char search_term[MAX_ENTRY_LENGTH];

    printf("Enter search term: ");
    scanf("%s", search_term);

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, search_term)) {
            printf("%s\n%s\n", entries[i].title, entries[i].content);
        }
    }
}

int main() {
    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");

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
            search_entries();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}