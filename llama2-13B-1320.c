//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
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

void init_digital_diary(digital_diary_t* dd) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        dd->entries[i].date[0] = 0;
        dd->entries[i].entry[0] = 0;
    }
    dd->current_entry = 0;
}

void add_entry(digital_diary_t* dd, char* date, char* entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (dd->entries[i].date[0] == 0) {
            strcpy(dd->entries[i].date, date);
            strcpy(dd->entries[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: No more space in digital diary\n");
    }
    dd->current_entry = i;
}

void print_entry(digital_diary_t* dd) {
    if (dd->current_entry == -1) {
        printf("No entries found\n");
    } else {
        printf("Date: %s\nEntry: %s\n", dd->entries[dd->current_entry].date, dd->entries[dd->current_entry].entry);
    }
}

int main() {
    digital_diary_t dd;
    init_digital_diary(&dd);

    // Add some entries
    add_entry(&dd, "Monday", "Woke up late");
    add_entry(&dd, "Tuesday", "Had a meeting");
    add_entry(&dd, "Wednesday", "Worked on a project");

    // Print the entries
    print_entry(&dd);

    return 0;
}