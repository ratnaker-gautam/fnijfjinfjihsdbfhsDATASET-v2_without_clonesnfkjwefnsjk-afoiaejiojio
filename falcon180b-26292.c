//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

int num_entries = 0;
Entry entries[MAX_ENTRIES];

void add_entry(char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Sorry, diary is full!\n");
        return;
    }

    Entry new_entry = {
       .title = title,
       .content = content,
       .timestamp = time(NULL)
    };

    strcpy(entries[num_entries].title, new_entry.title);
    strcpy(entries[num_entries].content, new_entry.content);
    entries[num_entries].timestamp = new_entry.timestamp;

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Title: %s\n", entries[i].title);
        printf("Content: %s\n", entries[i].content);
        printf("Timestamp: %s\n\n", ctime(&entries[i].timestamp));
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, keyword) || strstr(entries[i].content, keyword)) {
            printf("Entry %d:\n", i + 1);
            printf("Title: %s\n", entries[i].title);
            printf("Content: %s\n", entries[i].content);
            printf("Timestamp: %s\n\n", ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    srand(time(NULL));

    add_entry("First Entry", "This is my first entry in the digital diary.");
    add_entry("Second Entry", "I hope this diary will be useful for me.");

    view_entries();

    search_entries("first");

    return 0;
}