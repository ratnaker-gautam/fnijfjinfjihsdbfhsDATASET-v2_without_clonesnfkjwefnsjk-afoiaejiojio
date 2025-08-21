//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* entries, int count, char* content) {
    if(count >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(entries[count].date, sizeof(entries[count].date), "%Y-%m-%d", tm);
    strftime(entries[count].time, sizeof(entries[count].time), "%H:%M:%S", tm);

    strcpy(entries[count].content, content);
    printf("Entry added successfully.\n");
}

void view_entries(struct entry* entries, int count) {
    printf("Entries:\n");

    for(int i=0; i<count; i++) {
        printf("%s %s - %s\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

void delete_entry(struct entry* entries, int count, int index) {
    if(index >= count) {
        printf("Error: Index out of range.\n");
        return;
    }

    for(int i=index; i<count-1; i++) {
        strcpy(entries[i].date, entries[i+1].date);
        strcpy(entries[i].time, entries[i+1].time);
        strcpy(entries[i].content, entries[i+1].content);
    }

    count--;
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int count = 0;

    add_entry(entries, count, "Hello World!");
    add_entry(entries, count, "This is a test entry.");
    view_entries(entries, count);

    delete_entry(entries, count, 1);
    view_entries(entries, count);

    return 0;
}