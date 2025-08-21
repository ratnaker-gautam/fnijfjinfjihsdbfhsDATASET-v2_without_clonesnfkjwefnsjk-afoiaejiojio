//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* query) {
    int matches = 0;

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, query)) {
            printf("%s: %s\n", entries[i].date, entries[i].entry);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No matches found.\n");
    }
}

int main() {
    srand(time(NULL));

    char* entries_file = "entries.txt";
    FILE* fp = fopen(entries_file, "r");

    if (fp == NULL) {
        printf("Error: could not open %s.\n", entries_file);
        return 1;
    }

    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, fp)!= NULL) {
        char* date = strtok(line, ":");
        if (date == NULL) {
            continue;
        }

        char* entry = strtok(NULL, "\n");
        if (entry == NULL) {
            continue;
        }

        add_entry(date, entry);
    }

    fclose(fp);

    int choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. Print entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char date[11];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);

                char entry[MAX_ENTRY_LENGTH];
                printf("Enter entry: ");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                entry[strcspn(entry, "\n")] = '\0';

                add_entry(date, entry);
                break;
            }
            case 2:
                print_entries();
                break;
            case 3: {
                char query[MAX_ENTRY_LENGTH];
                printf("Enter search query: ");
                fgets(query, MAX_ENTRY_LENGTH, stdin);
                query[strcspn(query, "\n")] = '\0';

                search_entries(query);
                break;
            }
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}