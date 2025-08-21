//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char type[MAX_ENTRY_LENGTH];
    int duration;
    int calories;
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* type, int duration, int calories) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].type, type, MAX_ENTRY_LENGTH);
    entries[num_entries].duration = duration;
    entries[num_entries].calories = calories;
    entries[num_entries].timestamp = time(NULL);

    num_entries++;
}

void print_entries() {
    printf("Type\tDuration (s)\tCalories\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        struct tm* tm = localtime(&entries[i].timestamp);
        char timestamp_str[20];
        strftime(timestamp_str, 20, "%Y-%m-%d %H:%M:%S", tm);

        printf("%s\t%d\t%d\t%s\n", entries[i].type, entries[i].duration, entries[i].calories, timestamp_str);
    }
}

int main() {
    add_entry("Running", 30, 300);
    add_entry("Cycling", 60, 600);
    add_entry("Swimming", 45, 450);

    print_entries();

    return 0;
}