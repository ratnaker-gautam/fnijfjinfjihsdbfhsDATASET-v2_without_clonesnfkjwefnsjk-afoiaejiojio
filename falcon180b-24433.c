//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 5000

struct entry {
    char title[100];
    char content[MAX_ENTRY_SIZE];
    time_t timestamp;
};

int num_entries = 0;
struct entry diary[MAX_ENTRIES];

void add_entry(char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    struct entry* new_entry = &diary[num_entries];
    strcpy(new_entry->title, title);
    strcpy(new_entry->content, content);
    new_entry->timestamp = time(NULL);

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Title\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", diary[i].title, ctime(&diary[i].timestamp));
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Search results for '%s':\n", keyword);
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].content, keyword)) {
            printf("%s\t%s\n", diary[i].title, ctime(&diary[i].timestamp));
        }
    }
}

int main() {
    srand(time(NULL));

    add_entry("My First Entry", "This is my first entry in the digital diary.");
    add_entry("My Second Entry", "I am enjoying writing in this digital diary.");

    view_entries();

    search_entries("first");

    return 0;
}