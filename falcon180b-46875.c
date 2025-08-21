//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    char date[20];
    char time[10];
    char content[1000];
};

void add_entry(struct entry* entries, int num_entries, char* date, char* time, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].content, content);

    num_entries++;
}

void view_entries(struct entry* entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("Date: %s\n", entries[i].date);
        printf("Time: %s\n", entries[i].time);
        printf("Content: %s\n\n", entries[i].content);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    char* date = "January 1, 2022";
    char* time = "12:00:00";
    char* content = "Happy new year! ";
    add_entry(entries, num_entries, date, time, content);

    date = "January 2, 2022";
    time = "10:30:00";
    content = "Went for a walk in the park. ";
    add_entry(entries, num_entries, date, time, content);

    view_entries(entries, num_entries);

    return 0;
}