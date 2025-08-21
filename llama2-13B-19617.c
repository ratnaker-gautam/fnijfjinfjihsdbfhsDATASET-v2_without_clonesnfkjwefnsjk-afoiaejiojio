//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int curr_entry;
} digital_diary_t;

void init_diary(digital_diary_t *dd) {
    memset(dd->entries, 0, sizeof(diary_entry_t) * DIARY_SIZE);
    dd->curr_entry = 0;
}

void add_entry(digital_diary_t *dd, char *date, char *entry) {
    if (dd->curr_entry == DIARY_SIZE) {
        printf("Digital diary is full. Please delete some entries before adding new ones.\n");
        return;
    }

    strcpy(dd->entries[dd->curr_entry].date, date);
    strcpy(dd->entries[dd->curr_entry].entry, entry);
    dd->curr_entry++;
}

void display_entries(digital_diary_t *dd) {
    int i;
    for (i = 0; i < dd->curr_entry; i++) {
        printf("%d. %s: %s\n", i + 1, dd->entries[i].date, dd->entries[i].entry);
    }
}

int main() {
    digital_diary_t dd;
    char date[20];
    char entry[ENTRY_SIZE];

    init_diary(&dd);

    // Add some entries
    add_entry(&dd, "January 1st", "Happy New Year!");
    add_entry(&dd, "January 2nd", "Went to the beach.");
    add_entry(&dd, "January 3rd", "Visited a museum.");

    // Display the entries
    display_entries(&dd);

    return 0;
}