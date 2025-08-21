//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_LENGTH 20

struct entry {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
    int index;
};

int compare_name(const void *a, const void *b) {
    const struct entry *entry1 = a;
    const struct entry *entry2 = b;

    return strcmp(entry1->name, entry2->name);
}

int compare_number(const void *a, const void *b) {
    const struct entry *entry1 = a;
    const struct entry *entry2 = b;

    return strcmp(entry1->number, entry2->number);
}

void sort_entries(struct entry *entries, int count, int (*comparator)(const void *, const void *)) {
    qsort(entries, count, sizeof(struct entry), comparator);
}

int main() {
    FILE *file;
    char line[MAX_NAME_LENGTH + MAX_NUMBER_LENGTH + 2];
    struct entry entries[MAX_ENTRIES];
    int count = 0;

    file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (count >= MAX_ENTRIES) {
            printf("Maximum number of entries reached\n");
            break;
        }

        char *name_start = line;
        char *number_start = strchr(line, ',');
        if (number_start == NULL) {
            printf("Invalid format: %s\n", line);
            continue;
        }

        *number_start = '\0';
        number_start++;

        strncpy(entries[count].name, name_start, MAX_NAME_LENGTH - 1);
        strncpy(entries[count].number, number_start, MAX_NUMBER_LENGTH - 1);
        entries[count].index = count;

        count++;
    }

    fclose(file);

    sort_entries(entries, count, compare_name);
    printf("Sorted by name:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", entries[i].name, entries[i].number);
    }

    sort_entries(entries, count, compare_number);
    printf("\nSorted by number:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", entries[i].name, entries[i].number);
    }

    return 0;
}