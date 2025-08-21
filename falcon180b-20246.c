//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char exercise[30];
    int duration;
    time_t timestamp;
} Entry;

void add_entry(Entry entries[], int num_entries, char* exercise, int duration) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].exercise, exercise);
    entries[num_entries].duration = duration;
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void display_entries(Entry entries[], int num_entries) {
    printf("Fitness Tracker\n");

    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Exercise\tDuration\tTimestamp\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\t%s\n", entries[i].exercise, entries[i].duration, ctime(&entries[i].timestamp));
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "Running", 30);
    add_entry(entries, num_entries, "Jumping Jacks", 20);
    add_entry(entries, num_entries, "Push-Ups", 15);

    display_entries(entries, num_entries);

    return 0;
}