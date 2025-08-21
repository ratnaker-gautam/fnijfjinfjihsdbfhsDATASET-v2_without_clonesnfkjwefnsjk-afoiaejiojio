//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct diary_entry {
    char timestamp[20];
    char entry[MAX_ENTRY_LENGTH];
};

struct diary {
    int num_entries;
    struct diary_entry entries[MAX_ENTRIES];
};

void create_diary(struct diary *diary) {
    diary->num_entries = 0;
}

void add_entry(struct diary *diary, char *entry) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(diary->entries[diary->num_entries].timestamp, sizeof(diary->entries[diary->num_entries].timestamp), "%Y-%m-%d %H:%M:%S", tm);
    strcpy(diary->entries[diary->num_entries].entry, entry);
    diary->num_entries++;
}

void print_entry(struct diary_entry *entry) {
    printf("%s\n", entry->timestamp);
    printf("%s\n\n", entry->entry);
}

void print_diary(struct diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        print_entry(&diary->entries[i]);
    }
}

void search_diary(struct diary *diary, char *query) {
    for (int i = 0; i < diary->num_entries; i++) {
        if (strstr(diary->entries[i].entry, query) != NULL) {
            print_entry(&diary->entries[i]);
        }
    }
}

int main() {
    struct diary diary;
    create_diary(&diary);

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("Enter your diary entry (or 'q' to quit): ");
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "q\n") == 0) {
            break;
        }
        add_entry(&diary, input);
    }

    printf("\nYour diary entries:\n");
    print_diary(&diary);

    printf("\nEnter a search query: ");
    fgets(input, sizeof(input), stdin);
    search_diary(&diary, input);

    return 0;
}