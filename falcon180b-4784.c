//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_ENTRY 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_ENTRY][20];
    int num_numbers;
} entry_t;

void add_entry(entry_t *entries, int num_entries, char *name, char *number) {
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

void print_entry(entry_t entry) {
    printf("Name: %s\n", entry.name);
    printf("Numbers:\n");
    int i;
    for (i = 0; i < entry.num_numbers; i++) {
        printf("  %s\n", entry.numbers[i]);
    }
}

void print_entries(entry_t entries[], int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        print_entry(entries[i]);
    }
}

int main() {
    entry_t entries[100];
    int num_entries = 0;

    char name[MAX_NAME_LENGTH];
    char number[20];

    printf("Enter name: ");
    scanf("%s", name);

    while (1) {
        printf("Enter phone number (or leave blank to finish): ");
        scanf("%s", number);

        if (strcmp(number, "") == 0) {
            break;
        }

        add_entry(entries, num_entries, name, number);
    }

    print_entries(entries, num_entries);

    return 0;
}