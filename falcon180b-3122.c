//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500
#define MAX_TAG_LENGTH 50

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
    char tags[MAX_TAG_LENGTH];
} Entry;

int num_entries = 0;
Entry entries[MAX_ENTRIES];

void add_entry(char* date, char* entry, char* tags) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    strcpy(entries[num_entries].tags, tags);

    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Date\tEntry\tTags\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].entry, entries[i].tags);
    }
}

void search_entries(char* search_term) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    int count = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, search_term)!= NULL || strstr(entries[i].tags, search_term)!= NULL) {
            printf("%s\t%s\t%s\n", entries[i].date, entries[i].entry, entries[i].tags);
            count++;
        }
    }

    if (count == 0) {
        printf("No results found.\n");
    }
}

int main() {
    time_t now = time(NULL);
    char date[20];
    strftime(date, 20, "%Y-%m-%d", localtime(&now));

    add_entry(date, "My first entry", "diary, personal");
    add_entry(date, "I had a great day today!", "happy, joyful");

    print_entries();

    search_entries("happy");

    return 0;
}