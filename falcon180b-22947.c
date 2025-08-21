//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: innovative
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
} entry;

int compare(const void *a, const void *b) {
    entry *entry_a = (entry *)a;
    entry *entry_b = (entry *)b;

    return strcmp(entry_a->name, entry_b->name);
}

int main() {
    FILE *file;
    entry entries[MAX_ENTRIES];
    int num_entries = 0;
    char line[100];

    file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (num_entries >= MAX_ENTRIES) {
            printf("Phone book is full.\n");
            break;
        }

        char *name = strtok(line, ",");
        char *number = strtok(NULL, ",");

        if (name == NULL || number == NULL) {
            printf("Invalid entry.\n");
            continue;
        }

        strcpy(entries[num_entries].name, name);
        strcpy(entries[num_entries].number, number);

        num_entries++;
    }

    fclose(file);
    qsort(entries, num_entries, sizeof(entry), compare);

    printf("Name\tNumber\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].name, entries[i].number);
    }

    return 0;
}