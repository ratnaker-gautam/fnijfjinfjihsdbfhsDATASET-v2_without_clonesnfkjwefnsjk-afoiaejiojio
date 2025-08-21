//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_BOOK_SIZE 100
#define ENTRY_LENGTH 256

typedef struct {
    char date[20];
    char entry[ENTRY_LENGTH];
} entry_t;

entry_t entries[GRATITUDE_BOOK_SIZE];
int curr_entry = 0;

void init_entries() {
    int i;
    for (i = 0; i < GRATITUDE_BOOK_SIZE; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
    }
}

void add_entry(char *date, char *entry) {
    if (curr_entry >= GRATITUDE_BOOK_SIZE) {
        printf("Error: No more space in gratitude book!\n");
        return;
    }
    strcpy(entries[curr_entry].date, date);
    strcpy(entries[curr_entry].entry, entry);
    curr_entry++;
}

void display_entries() {
    int i;
    for (i = 0; i < curr_entry; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    init_entries();

    // Add some entries
    add_entry("March 12, 2023", "Had a great breakfast with my family");
    add_entry("March 13, 2023", "Finished a challenging project at work");
    add_entry("March 14, 2023", "Received a kind message from a friend");

    // Display the entries
    display_entries();

    return 0;
}