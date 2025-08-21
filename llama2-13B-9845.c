//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1024
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

typedef struct {
    diary_entry_t entries[DIARY_SIZE];
    int current_entry;
} diary_t;

void init_diary(diary_t* d) {
    memset(d, 0, sizeof(diary_t));
}

void add_entry(diary_t* d, const char* date, const char* entry) {
    int i = d->current_entry % DIARY_SIZE;
    strcpy(d->entries[i].date, date);
    strcpy(d->entries[i].entry, entry);
    d->current_entry++;
}

void read_entry(diary_t* d, char** date, char** entry) {
    int i = d->current_entry % DIARY_SIZE;
    *date = d->entries[i].date;
    *entry = d->entries[i].entry;
}

void print_diary(diary_t* d) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s: %s\n", d->entries[i].date, d->entries[i].entry);
    }
}

int main() {
    diary_t d;
    init_diary(&d);

    // Add some entries
    add_entry(&d, "January 1st", "New Year's resolutions");
    add_entry(&d, "January 2nd", "First day at new job");
    add_entry(&d, "January 3rd", "First weekend adventure");

    // Read an entry
    char* date;
    char* entry;
    read_entry(&d, &date, &entry);
    printf("Read entry: %s - %s\n", date, entry);

    // Print the diary
    print_diary(&d);

    return 0;
}