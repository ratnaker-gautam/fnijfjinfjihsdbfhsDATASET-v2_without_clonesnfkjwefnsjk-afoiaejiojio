//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char activity[MAX_ENTRY_LENGTH];
    time_t start_time;
    time_t end_time;
    int duration;
} Entry;

int num_entries = 0;
Entry entries[MAX_ENTRIES];

void add_entry(char* activity) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].activity, activity, MAX_ENTRY_LENGTH);
    entries[num_entries].start_time = time(NULL);
    entries[num_entries].duration = 0;
    num_entries++;
}

void update_entry(int index, time_t end_time) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }

    entries[index].end_time = end_time;
    entries[index].duration = difftime(entries[index].end_time, entries[index].start_time);
}

void print_entries() {
    printf("Fitness Tracker:\n");
    printf("-----------------\n");
    printf("Index\tActivity\tStart Time\tEnd Time\tDuration\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d\t%s\t%s\t%s\t%d seconds\n", i, entries[i].activity, ctime(&entries[i].start_time), ctime(&entries[i].end_time), entries[i].duration);
    }
    printf("-----------------\n");
}

int main() {
    add_entry("Running");
    add_entry("Cycling");
    update_entry(0, time(NULL));
    print_entries();

    return 0;
}