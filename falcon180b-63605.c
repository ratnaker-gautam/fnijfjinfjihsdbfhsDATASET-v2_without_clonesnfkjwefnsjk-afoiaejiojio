//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 20

struct entry {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
};

int compare_names(const void *a, const void *b) {
    return strcasecmp(((struct entry *)a)->name, ((struct entry *)b)->name);
}

int compare_numbers(const void *a, const void *b) {
    return strcasecmp(((struct entry *)a)->number, ((struct entry *)b)->number);
}

void print_entry(struct entry *entry) {
    printf("%s: %s\n", entry->name, entry->number);
}

int main() {
    char line[MAX_NAME_LEN + MAX_NUMBER_LEN + 2];
    char *name, *number;
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    printf("Enter phone book entries (name:number):\n");
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        name = strtok(line, ":");
        number = strtok(NULL, ":");

        if (name == NULL || number == NULL) {
            printf("Invalid entry: %s\n", line);
            continue;
        }

        if (num_entries >= MAX_ENTRIES) {
            printf("Phone book is full.\n");
            break;
        }

        strcpy(entries[num_entries].name, name);
        strcpy(entries[num_entries].number, number);
        num_entries++;
    }

    qsort(entries, num_entries, sizeof(struct entry), compare_names);

    for (int i = 0; i < num_entries; i++) {
        print_entry(&entries[i]);
    }

    return 0;
}