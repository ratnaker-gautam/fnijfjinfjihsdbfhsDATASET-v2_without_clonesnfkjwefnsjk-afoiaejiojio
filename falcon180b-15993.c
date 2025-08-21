//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 50

typedef struct {
    char name[MAX_ENTRY_LENGTH];
    int duration;
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, int duration) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].name, name, MAX_ENTRY_LENGTH);
    entries[num_entries].duration = duration;
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void display_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Name\tDuration\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\t%s", entries[i].name, entries[i].duration, ctime(&entries[i].timestamp));
    }
}

int main() {
    add_entry("Jogging", 30);
    add_entry("Swimming", 45);
    add_entry("Cycling", 60);

    display_entries();

    return 0;
}