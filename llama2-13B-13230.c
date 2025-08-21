//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define ENTRY_LENGTH 256

typedef struct {
    char date[20];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

diary_entry_t diary[DIARY_MAX_ENTRIES];
int current_entry = 0;

void init_diary() {
    for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void add_entry(char *date, char *entry) {
    if (current_entry == DIARY_MAX_ENTRIES) {
        printf("Diary is full, cannot add new entry\n");
        return;
    }

    strcpy(diary[current_entry].date, date);
    strcpy(diary[current_entry].entry, entry);
    current_entry++;
}

void view_diary() {
    for (int i = 0; i < current_entry; i++) {
        printf("Date: %s\n", diary[i].date);
        printf("Entry: %s\n", diary[i].entry);
    }
}

int main() {
    init_diary();

    while (1) {
        char date[20];
        char entry[ENTRY_LENGTH];

        printf("Enter date (format: mm/dd/yy): ");
        fgets(date, 20, stdin);

        printf("Enter entry: ");
        fgets(entry, ENTRY_LENGTH, stdin);

        add_entry(date, entry);

        view_diary();
    }

    return 0;
}