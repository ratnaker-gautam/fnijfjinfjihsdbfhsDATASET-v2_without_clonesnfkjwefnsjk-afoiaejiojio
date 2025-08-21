//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry_t;

void add_entry(entry_t entries[], int count, const char* name, const char* number) {
    if (count >= MAX_ENTRIES) {
        fprintf(stderr, "Phone book is full.\n");
        return;
    }

    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            fprintf(stderr, "Duplicate entry for %s.\n", name);
            return;
        }
    }

    strncpy(entries[count].name, name, MAX_NAME_LENGTH);
    strncpy(entries[count].number, number, MAX_NUMBER_LENGTH);
    count++;
}

void search_entry(entry_t entries[], int count, const char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("%s: %s\n", entries[i].name, entries[i].number);
            return;
        }
    }

    printf("No entry found for %s.\n", name);
}

void delete_entry(entry_t entries[], int count, const char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i + 1], (count - i - 1) * sizeof(entry_t));
            count--;
            return;
        }
    }

    fprintf(stderr, "No entry found for %s.\n", name);
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int count = 0;

    add_entry(entries, count, "Linus Torvalds", "123-4567");
    add_entry(entries, count, "Richard Stallman", "987-6543");

    search_entry(entries, count, "Linus Torvalds");
    delete_entry(entries, count, "Linus Torvalds");

    return 0;
}