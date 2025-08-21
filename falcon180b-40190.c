//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512

struct metadata_entry {
    char key[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
};

struct metadata_entry *metadata_table = NULL;
int metadata_count = 0;

void init_metadata_table() {
    metadata_table = (struct metadata_entry *)malloc(sizeof(struct metadata_entry));
    if (metadata_table == NULL) {
        printf("Error: Failed to allocate memory for metadata table\n");
        exit(1);
    }
    metadata_count = 0;
}

void add_metadata_entry(char *key, char *value) {
    if (metadata_count >= MAX_LINE_LENGTH) {
        printf("Error: Metadata table is full\n");
        return;
    }

    strcpy(metadata_table[metadata_count].key, key);
    strcpy(metadata_table[metadata_count].value, value);

    metadata_count++;
}

void print_metadata_table() {
    printf("Metadata Table:\n");
    printf("-----------------\n");
    for (int i = 0; i < metadata_count; i++) {
        printf("%s: %s\n", metadata_table[i].key, metadata_table[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *key, *value;

    init_metadata_table();

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (strstr(line, "Metadata:")!= NULL) {
            key = strtok(line, " ");
            value = strtok(NULL, " ");

            if (key == NULL || value == NULL) {
                printf("Error: Invalid metadata format\n");
                continue;
            }

            add_metadata_entry(key, value);
        }
    }

    print_metadata_table();

    return 0;
}