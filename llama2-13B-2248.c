//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void init_entries() {
    memset(entries, 0, sizeof(entries));
}

void add_entry(const char *date, const char *entry) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    strftime(entries[curr_entry].date, sizeof(entries[curr_entry].date), "%Y-%m-%d %H:%M:%S", localtime(&tv.tv_sec));
    strcpy(entries[curr_entry].entry, entry);
    curr_entry++;
    if (curr_entry >= MAX_ENTRIES) {
        curr_entry = 0;
    }
}

void display_entries() {
    int i;
    for (i = 0; i < curr_entry; i++) {
        printf("%s\n", entries[i].date);
        printf("%s\n", entries[i].entry);
    }
}

int main() {
    init_entries();

    // Add some entries
    add_entry("2023-02-01 10:00:00", "Woke up early and went for a run.");
    add_entry("2023-02-02 12:00:00", "Had lunch with a friend.");
    add_entry("2023-02-03 14:00:00", "Worked on a project and made good progress.");

    // Display the entries
    display_entries();

    return 0;
}