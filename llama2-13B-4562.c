//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: optimized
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
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: Diary is full. Please delete some entries before adding new ones.\n");
    }
}

void display_entry(digital_diary_t *dd) {
    if (dd->current_entry < DIARY_SIZE) {
        printf("[%s] %s\n", dd->entries[dd->current_entry].date, dd->entries[dd->current_entry].entry);
    } else {
        printf("No more entries.\n");
    }
    dd->current_entry++;
}

int main() {
    digital_diary_t dd;
    init_diary(&dd);

    char date[20];
    char entry[ENTRY_SIZE];

    while (1) {
        printf("Enter date (format: mm/dd/yyyy): ");
        fgets(date, 20, stdin);
        printf("Enter entry: ");
        fgets(entry, ENTRY_SIZE, stdin);

        add_entry(&dd, date, entry);
        display_entry(&dd);
    }

    return 0;
}