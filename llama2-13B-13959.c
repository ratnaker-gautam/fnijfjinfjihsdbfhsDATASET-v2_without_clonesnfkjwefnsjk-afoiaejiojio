//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DAY_COUNT 365
#define ENTRY_COUNT 5

typedef struct {
    int day;
    char entry[50];
} entry_t;

entry_t entries[ENTRY_COUNT];
int curr_entry = 0;

void add_entry(char *message) {
    if (curr_entry == ENTRY_COUNT) {
        printf("Digital Diary is full! Choose a different day to add an entry.\n");
        return;
    }
    strcpy(entries[curr_entry].entry, message);
    entries[curr_entry].day = get_day();
    curr_entry++;
}

int get_day() {
    int day = (rand() % DAY_COUNT) + 1;
    return day;
}

void display_entries() {
    for (int i = 0; i < ENTRY_COUNT; i++) {
        printf("%d: %s\n", entries[i].day, entries[i].entry);
    }
}

int main() {
    for (int i = 0; i < ENTRY_COUNT; i++) {
        entries[i].entry[0] = '\0';
    }

    while (1) {
        printf("Add an entry for day %d: ", get_day());
        char message[50];
        fgets(message, 50, stdin);
        add_entry(message);

        display_entries();

        printf("Continue? (y/n): ");
        char answer = getchar();
        if (answer == 'n') {
            break;
        }
    }

    return 0;
}