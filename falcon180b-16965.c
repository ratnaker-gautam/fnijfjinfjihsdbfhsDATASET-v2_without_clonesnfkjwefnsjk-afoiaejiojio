//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].date, date, 20);
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);

    num_entries++;
}

void view_entries() {
    printf("Date\tEntry\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s\t%s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    char* entries_file = "entries.txt";
    FILE* fp = fopen(entries_file, "r");

    if (fp == NULL) {
        printf("Error: Unable to open %s.\n", entries_file);
        return 1;
    }

    while (fgets(entries[num_entries].date, 20, fp)!= NULL) {
        fgets(entries[num_entries].entry, MAX_ENTRY_LENGTH, fp);
        num_entries++;
    }

    fclose(fp);

    int choice;
    char date[20];
    char entry[MAX_ENTRY_LENGTH];

    do {
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Save entries\n");
        printf("5. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter entry: ");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                add_entry(date, entry);
                break;

            case 2:
                view_entries();
                break;

            case 3:
                printf("Enter keyword: ");
                scanf("%s", entry);
                search_entries(entry);
                break;

            case 4:
                fp = fopen(entries_file, "w");

                if (fp == NULL) {
                    printf("Error: Unable to open %s.\n", entries_file);
                    break;
                }

                for (int i = 0; i < num_entries; i++) {
                    fprintf(fp, "%s\n%s\n", entries[i].date, entries[i].entry);
                }

                fclose(fp);
                printf("Entries saved to %s.\n", entries_file);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}