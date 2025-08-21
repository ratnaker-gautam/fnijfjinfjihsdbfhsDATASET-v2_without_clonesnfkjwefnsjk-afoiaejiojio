//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    strcpy(entries[num_entries].entry, text);
    entries[num_entries].timestamp = now;
    num_entries++;

    printf("Entry added: %s\n", text);
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Entry Timestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s\n", ctime(&entries[i].timestamp), entries[i].entry);
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s\n", entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");

    int choice;
    do {
        printf("\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char text[MAX_ENTRY_LENGTH];
                printf("\n");
                printf("Enter your entry: ");
                fgets(text, MAX_ENTRY_LENGTH, stdin);
                add_entry(text);
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char keyword[MAX_ENTRY_LENGTH];
                printf("\n");
                printf("Enter the keyword to search: ");
                fgets(keyword, MAX_ENTRY_LENGTH, stdin);
                search_entries(keyword);
                break;
            case 4:
                printf("\n");
                printf("Exiting...\n");
                break;
            default:
                printf("\n");
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 4);

    return 0;
}