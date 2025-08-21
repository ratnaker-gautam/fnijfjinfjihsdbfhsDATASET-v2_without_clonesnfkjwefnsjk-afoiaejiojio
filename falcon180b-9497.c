//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char title[100];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void edit_entry(int index, char* title, char* content) {
    if (index < 0 || index >= num_entries) {
        printf("Error: invalid entry index.\n");
        return;
    }

    strcpy(entries[index].title, title);
    strcpy(entries[index].content, content);
    entries[index].timestamp = time(NULL);
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: invalid entry index.\n");
        return;
    }

    memmove(&entries[index], &entries[index+1], (num_entries-index-1)*sizeof(Entry));
    num_entries--;
}

void display_entries() {
    printf("Title\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].title, ctime(&entries[i].timestamp));
    }
}

int main() {
    add_entry("My First Entry", "This is my first diary entry. I hope to write many more!");
    display_entries();

    add_entry("A New Day", "Today is a new day. I feel refreshed and ready to take on the world!");
    display_entries();

    edit_entry(0, "My Updated First Entry", "I realized I made a typo in my first entry, so I fixed it.");
    display_entries();

    delete_entry(1);
    display_entries();

    return 0;
}