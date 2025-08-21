//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    char date[32];
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

typedef struct {
    int num_entries;
    Entry entries[MAX_ENTRIES];
} Diary;

void init_diary(Diary* diary) {
    diary->num_entries = 0;
}

int add_entry(Diary* diary, const char* entry) {
    if (diary->num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return 1;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(diary->entries[diary->num_entries].date, sizeof(diary->entries[diary->num_entries].date), "%Y-%m-%d", tm);
    diary->entries[diary->num_entries].timestamp = now;
    strncpy(diary->entries[diary->num_entries].entry, entry, MAX_ENTRY_LENGTH);

    diary->num_entries++;

    return 0;
}

int view_entries(Diary* diary) {
    printf("Date\tEntry\n");
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s\t%s\n", diary->entries[i].date, diary->entries[i].entry);
    }

    return 0;
}

int search_entries(Diary* diary, const char* keyword) {
    for (int i = 0; i < diary->num_entries; i++) {
        if (strstr(diary->entries[i].entry, keyword)) {
            printf("Date: %s\nEntry:\n%s\n", diary->entries[i].date, diary->entries[i].entry);
        }
    }

    return 0;
}

int main() {
    Diary diary;
    init_diary(&diary);

    int choice;
    do {
        printf("1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            {
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter your entry:\n");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                add_entry(&diary, entry);
            }
            break;

        case 2:
            view_entries(&diary);
            break;

        case 3:
            {
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search:\n");
                fgets(keyword, MAX_ENTRY_LENGTH, stdin);
                search_entries(&diary, keyword);
            }
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}