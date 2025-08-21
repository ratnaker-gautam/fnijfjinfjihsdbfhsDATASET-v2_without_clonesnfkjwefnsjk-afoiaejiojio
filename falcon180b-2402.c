//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    Entry new_entry;
    strcpy(new_entry.title, title);
    strcpy(new_entry.content, content);
    new_entry.timestamp = time(NULL);

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].title, title) == 0) {
            printf("Error: Entry with that title already exists.\n");
            return;
        }
    }

    memcpy(&entries[num_entries], &new_entry, sizeof(Entry));
    num_entries++;
}

void view_entry(char* title) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].title, title) == 0) {
            printf("Title: %s\n", entries[i].title);
            printf("Content: %s\n", entries[i].content);
            printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
            return;
        }
    }

    printf("Error: Entry not found.\n");
}

void delete_entry(char* title) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].title, title) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(Entry) * (num_entries - i - 1));
            num_entries--;
            return;
        }
    }

    printf("Error: Entry not found.\n");
}

void list_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s\n", entries[i].title);
    }
}

int main() {
    add_entry("First Entry", "Hello, world!");
    add_entry("Second Entry", "How are you doing today?");

    view_entry("First Entry");
    view_entry("Second Entry");

    delete_entry("Second Entry");

    list_entries();

    return 0;
}