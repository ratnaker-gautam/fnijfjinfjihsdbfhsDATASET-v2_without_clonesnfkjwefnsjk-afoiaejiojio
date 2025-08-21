//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_DIARY_MAX_ENTRIES 10
#define GRATITUDE_DIARY_ENTRY_LENGTH 256

typedef struct {
    char date[20];
    char entry[GRATITUDE_DIARY_ENTRY_LENGTH];
} gratitude_entry_t;

gratitude_entry_t entries[GRATITUDE_DIARY_MAX_ENTRIES];
int curr_entry = 0;

void add_entry(char *date, char *entry) {
    if (curr_entry == GRATITUDE_DIARY_MAX_ENTRIES) {
        printf("Gratitude diary is full, cannot add new entry\n");
        return;
    }
    strcpy(entries[curr_entry].date, date);
    strcpy(entries[curr_entry].entry, entry);
    curr_entry++;
}

void print_entries() {
    printf("Gratitude Diary:\n");
    for (int i = 0; i < curr_entry; i++) {
        printf("[%s] %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    setenv("GRATITUDE_DIARY_DATE", "2023-03-14", 1);
    setenv("GRATITUDE_DIARY_ENTRY_LENGTH", "256", 1);

    while (1) {
        char *date = getenv("GRATITUDE_DIARY_DATE");
        char *entry = getenv("GRATITUDE_DIARY_ENTRY");

        if (date && entry) {
            add_entry(date, entry);
        }

        if (curr_entry >= GRATITUDE_DIARY_MAX_ENTRIES) {
            print_entries();
            curr_entry = 0;
        }
    }

    return 0;
}