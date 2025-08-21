//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    char input[MAX_ENTRY_LENGTH + 1];
    printf("Enter your entry: ");
    fgets(input, MAX_ENTRY_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    strcpy(entries[num_entries].entry, input);

    time_t now = time(NULL);
    strftime(entries[num_entries].date, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
    num_entries++;

    printf("Entry added successfully!\n");
}

void view_entries() {
    printf("Viewing entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char *keyword) {
    printf("Searching for '%s':\n", keyword);
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s: %s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    printf("Welcome to your digital diary!\n");
    while (1) {
        printf("\n");
        printf("1. Add an entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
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
            char keyword[MAX_ENTRY_LENGTH + 1];
            printf("Enter a keyword to search: ");
            fgets(keyword, MAX_ENTRY_LENGTH, stdin);
            keyword[strcspn(keyword, "\n")] = '\0'; // Remove newline character
            search_entries(keyword);
            break;
        case 4:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}