//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char title[50];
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

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char date_str[20];
    strftime(date_str, 20, "%Y-%m-%d %H:%M:%S", tm);

    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    entries[num_entries].timestamp = now;

    printf("Entry added: %s\n", date_str);
    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Title\t\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t\t%s\n", entries[i].title, ctime(&entries[i].timestamp));
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Search results for '%s':\n", keyword);
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, keyword)) {
            printf("%s\t\t%s\n", entries[i].title, ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    srand(time(NULL));

    add_entry("First entry", "Hello, world!");
    add_entry("Second entry", "This is my digital diary.");

    view_entries();

    search_entries("world");

    return 0;
}