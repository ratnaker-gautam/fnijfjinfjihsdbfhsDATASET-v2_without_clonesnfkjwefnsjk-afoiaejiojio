//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

void add_entry(Entry entries[], int num_entries, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm tm_now = *localtime(&now);
    char date[20];
    strftime(date, 20, "%Y-%m-%d %H:%M:%S", &tm_now);

    strncpy(entries[num_entries].content, content, MAX_ENTRY_LENGTH - 1);
    entries[num_entries].content[MAX_ENTRY_LENGTH - 1] = '\0';
    entries[num_entries].timestamp = now;

    printf("Entry added on %s:\n%s\n", date, entries[num_entries].content);
    num_entries++;
}

void view_entries(Entry entries[], int num_entries) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Viewing entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n%s\nAdded on %s\n", i+1, entries[i].content, ctime(&entries[i].timestamp));
    }
}

int main() {
    srand(time(NULL));
    int num_entries = 0;
    Entry entries[MAX_ENTRIES];

    printf("Welcome to the Digital Diary!\n");

    while (1) {
        printf("\nOptions:\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");

        int choice = rand() % 3 + 1;

        switch (choice) {
            case 1:
                char content[MAX_ENTRY_LENGTH];
                printf("Enter your entry:\n");
                fgets(content, MAX_ENTRY_LENGTH, stdin);

                add_entry(entries, num_entries, content);
                break;

            case 2:
                view_entries(entries, num_entries);
                break;

            case 3:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}