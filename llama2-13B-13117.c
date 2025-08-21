//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: accurate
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
    int current_entry;
} digital_diary_t;

void init_diary(digital_diary_t *dd) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        dd->entries[i].date[0] = '\0';
        dd->entries[i].entry[0] = '\0';
    }
    dd->current_entry = 0;
}

void add_entry(digital_diary_t *dd, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (dd->entries[i].date[0] == '\0') {
            strcpy(dd->entries[i].date, date);
            strcpy(dd->entries[i].entry, entry);
            dd->current_entry = i;
            break;
        }
    }
}

void print_entry(digital_diary_t *dd) {
    if (dd->current_entry >= 0) {
        printf("Date: %s\n", dd->entries[dd->current_entry].date);
        printf("Entry: %s\n", dd->entries[dd->current_entry].entry);
    } else {
        printf("No entries found.\n");
    }
}

int main() {
    digital_diary_t dd;
    char date[20];
    char entry[ENTRY_SIZE];

    init_diary(&dd);

    // Add some entries
    add_entry(&dd, "2023-02-20", "Went to the park");
    add_entry(&dd, "2023-02-21", "Visited a museum");
    add_entry(&dd, "2023-02-22", "Went shopping");

    // Print the entries
    print_entry(&dd);

    return 0;
}