//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char time[10];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

int num_entries = 0;
Entry entries[MAX_ENTRIES];

void add_entry(char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].entry, entry);

    num_entries++;
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }

    num_entries--;

    for (int i = index; i < num_entries; i++) {
        strcpy(entries[i].date, entries[i+1].date);
        strcpy(entries[i].time, entries[i+1].time);
        strcpy(entries[i].entry, entries[i+1].entry);
    }
}

void view_entries() {
    printf("Date | Time | Entry\n");
    printf("---------------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%-20s | %-10s | %s\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    add_entry("01/01/2022", "12:00 AM", "Hello world!");
    add_entry("02/02/2022", "01:23 PM", "This is a test entry.");

    view_entries();

    delete_entry(1);

    view_entries();

    return 0;
}