//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 500

typedef struct {
    char date[20];
    char time[20];
    char entry[MAX_ENTRY_LEN];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    strncpy(entries[num_entries].date, date, 20);
    strncpy(entries[num_entries].time, time, 20);
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LEN);

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    printf("Date\tTime\tEntry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    add_entry("01/01/2021", "12:00:00", "Hello, world!");
    add_entry("01/02/2021", "13:30:00", "I am learning C programming.");
    add_entry("01/03/2021", "15:45:00", "Today I wrote my first program.");

    view_entries();

    return 0;
}