//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100000
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct entry {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

int compare_entries(const void *a, const void *b) {
    const Entry *entry1 = a;
    const Entry *entry2 = b;
    return strcmp(entry1->name, entry2->name);
}

void print_index(Entry *entries, int num_entries) {
    printf("Index:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s -> %s\n", entries[i].name, entries[i].value);
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    FILE *file = fopen("database.txt", "r");
    if (file == NULL) {
        printf("Error opening database file.\n");
        return 1;
    }

    char line[MAX_VALUE_LENGTH];
    while (fgets(line, MAX_VALUE_LENGTH, file)!= NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) {
            printf("Invalid database entry: %s\n", line);
            continue;
        }
        strcpy(entries[num_entries].name, token);

        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Invalid database entry: %s\n", line);
            continue;
        }
        strcpy(entries[num_entries].value, token);

        num_entries++;
    }

    fclose(file);

    qsort(entries, num_entries, sizeof(Entry), compare_entries);

    print_index(entries, num_entries);

    return 0;
}