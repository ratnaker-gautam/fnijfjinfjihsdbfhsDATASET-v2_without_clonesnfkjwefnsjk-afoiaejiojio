//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char title[MAX_ENTRY_LENGTH];
    char content[MAX_ENTRY_LENGTH];
    int length;
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    entries[num_entries].length = strlen(content);
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void edit_entry(int index, char* title, char* content) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }

    strcpy(entries[index].title, title);
    strcpy(entries[index].content, content);
    entries[index].length = strlen(content);
    entries[index].timestamp = time(NULL);
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }

    for (int i = index; i < num_entries - 1; i++) {
        memcpy(&entries[i], &entries[i + 1], sizeof(Entry));
    }

    num_entries--;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n%s\n", entries[i].title, entries[i].content);
    }
}

int main() {
    add_entry("My First Entry", "This is my first diary entry. I hope to write many more!");
    add_entry("A New Day", "Today is a new day and I am excited to see what it brings.");
    print_entries();

    edit_entry(0, "My First Entry (Edited)", "I decided to change the content of my first entry.");
    print_entries();

    delete_entry(1);
    print_entries();

    return 0;
}