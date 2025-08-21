//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: random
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

void init_digital_diary(digital_diary_t *dd) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        strcpy(dd->entries[i].date, "");
        strcpy(dd->entries[i].entry, "");
    }
    dd->current_entry = 0;
}

void add_entry(digital_diary_t *dd, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (dd->current_entry == i) {
            strcpy(dd->entries[i].entry, entry);
            strcpy(dd->entries[i].date, date);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: No more space in diary!\n");
    }
}

void print_entry(digital_diary_t *dd) {
    printf("--- %s ---\n", dd->entries[dd->current_entry].date);
    printf("%s\n", dd->entries[dd->current_entry].entry);
}

int main() {
    digital_diary_t dd;
    init_digital_diary(&dd);

    char date[] = "January 1, 2023";
    char entry[] = "Started a new diary!";

    add_entry(&dd, date, entry);

    print_entry(&dd);

    char date2[] = "January 2, 2023";
    char entry2[] = "Went to the store and bought some milk.";

    add_entry(&dd, date2, entry2);

    print_entry(&dd);

    return 0;
}