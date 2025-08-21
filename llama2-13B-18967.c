//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_FILE "my_diary.dat"

typedef struct {
    char date[10];
    char entry[50];
} diary_entry_t;

diary_entry_t current_entry;

void init_diary() {
    current_entry.date[0] = '\0';
    current_entry.entry[0] = '\0';
}

void add_entry(char *date, char *entry) {
    strcpy(current_entry.date, date);
    strcpy(current_entry.entry, entry);
    write(DIARY_FILE, &current_entry, sizeof(diary_entry_t));
}

diary_entry_t read_entry() {
    diary_entry_t entry;
    read(DIARY_FILE, &entry, sizeof(diary_entry_t));
    return entry;
}

void display_entries() {
    diary_entry_t entry;
    while (read(DIARY_FILE, &entry, sizeof(diary_entry_t)) == sizeof(diary_entry_t)) {
        printf("%s - %s\n", entry.date, entry.entry);
    }
}

int main() {
    init_diary();

    // Add entries
    add_entry("2022-01-01", "First entry");
    add_entry("2022-01-02", "Second entry");
    add_entry("2022-01-03", "Third entry");

    // Display entries
    display_entries();

    return 0;
}