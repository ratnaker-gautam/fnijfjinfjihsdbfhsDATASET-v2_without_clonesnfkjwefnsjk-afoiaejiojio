//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
} Entry;

void add_entry(Entry *entries, int num_entries, char *date, char *time, char *content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].content, content);
    num_entries++;
}

void view_entries(Entry *entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s\n%s\n\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

void delete_entry(Entry *entries, int num_entries, char *date, char *time) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0 && strcmp(entries[i].time, time) == 0) {
            for (int j = i; j < num_entries - 1; j++) {
                strcpy(entries[j].date, entries[j + 1].date);
                strcpy(entries[j].time, entries[j + 1].time);
                strcpy(entries[j].content, entries[j + 1].content);
            }
            num_entries--;
            break;
        }
    }
}

void search_entries(Entry *entries, int num_entries, char *keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, keyword)!= NULL) {
            printf("%s %s\n%s\n\n", entries[i].date, entries[i].time, entries[i].content);
        }
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "2022-01-01", "12:00:00", "Hello, world!");
    add_entry(entries, num_entries, "2022-01-02", "15:30:00", "How are you doing?");
    add_entry(entries, num_entries, "2022-01-03", "18:45:00", "I'm doing great!");

    printf("Diary entries:\n");
    view_entries(entries, num_entries);

    delete_entry(entries, num_entries, "2022-01-02", "15:30:00");

    printf("\nDiary entries after deleting an entry:\n");
    view_entries(entries, num_entries);

    search_entries(entries, num_entries, "great");

    return 0;
}