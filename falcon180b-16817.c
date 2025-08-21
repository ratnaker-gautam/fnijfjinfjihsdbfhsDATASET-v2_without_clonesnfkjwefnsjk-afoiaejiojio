//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* new_entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].entry, new_entry);
    entries[num_entries].timestamp = time(0);
    num_entries++;
}

void display_entries() {
    printf("Digital Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].entry, ctime(&entries[i].timestamp));
    }
}

void search_entry(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s - %s\n", entries[i].entry, ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    srand(time(0));
    int choice;

    do {
        printf("Digital Diary Menu:\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Search Entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char new_entry[MAX_ENTRY_LENGTH];
                printf("Enter your new entry: ");
                fgets(new_entry, MAX_ENTRY_LENGTH, stdin);
                add_entry(new_entry);
                break;
            case 2:
                display_entries();
                break;
            case 3:
                char search_keyword[MAX_ENTRY_LENGTH];
                printf("Enter your search keyword: ");
                fgets(search_keyword, MAX_ENTRY_LENGTH, stdin);
                search_entry(search_keyword);
                break;
            case 4:
                printf("Exiting Digital Diary...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 4);

    return 0;
}