//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_ENTRY 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_ENTRY][20];
    int num_numbers;
} Entry;

void add_entry(Entry* entries, int num_entries, char* name, char* number) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            strcpy(entries[i].numbers[entries[i].num_numbers], number);
            entries[i].num_numbers++;
            return;
        }
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].numbers[0], number);
    entries[num_entries].num_numbers = 1;
    num_entries++;
}

void display_entry(Entry entry) {
    printf("Name: %s\n", entry.name);
    printf("Numbers:\n");
    int i;
    for (i = 0; i < entry.num_numbers; i++) {
        printf("  %s\n", entry.numbers[i]);
    }
}

void display_entries(Entry* entries, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        display_entry(entries[i]);
    }
}

int main() {
    Entry entries[100];
    int num_entries = 0;

    add_entry(entries, num_entries, "Alice", "123-4567");
    add_entry(entries, num_entries, "Bob", "987-6543");
    add_entry(entries, num_entries, "Charlie", "555-4321");

    display_entries(entries, num_entries);

    return 0;
}