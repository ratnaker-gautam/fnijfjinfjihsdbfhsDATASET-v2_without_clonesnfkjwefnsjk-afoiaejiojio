//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(const char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(entries[num_entries].text, text, MAX_ENTRY_LENGTH - 1);
    entries[num_entries].text[MAX_ENTRY_LENGTH - 1] = '\0';
    entries[num_entries].timestamp = now;

    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", entries[i].text, entries[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    add_entry("Dear Diary, today I started writing a digital diary program in C.");
    add_entry("I'm using an array to store the entries and keeping track of the number of entries.");

    print_entries();

    return 0;
}