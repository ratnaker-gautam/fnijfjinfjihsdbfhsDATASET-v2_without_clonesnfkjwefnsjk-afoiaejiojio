//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 100

typedef struct {
    char signature[64];
    char *filename;
} hash_table_entry;

unsigned long hash_function(char *str) {
    unsigned long hash = 0;
    int i;

    for (i = 0; i < strlen(str); i++) {
        hash += (unsigned char) str[i];
        hash *= 31;
    }

    return hash % TABLE_SIZE;
}

void add_to_table(hash_table_entry **table, char *signature, char *filename) {
    unsigned long hash = hash_function(signature);
    hash_table_entry *entry = (hash_table_entry *) malloc(sizeof(hash_table_entry));

    strcpy(entry->signature, signature);
    entry->filename = filename;

    table[hash] = entry;
}

int scan_file(hash_table_entry **table, char *filename) {
    unsigned long hash = hash_function(filename);
    hash_table_entry *entry = table[hash];

    FILE *file = fopen(filename, "rb");
    char buffer[1024];
    size_t bytes_read;
    int i;

    if (!file) {
        perror("Error opening file");
        return 1;
    }

    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), file))) {
        for (i = 0; i < bytes_read; i++) {
            if (isalpha(buffer[i])) {
                continue;
            }

            int len = strlen(entry->signature);
            if (len > 63) {
                continue;
            }

            if (strncmp(entry->signature, &buffer[i], len) == 0) {
                printf("%s: Malware detected!\n", filename);
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

int main() {
    hash_table_entry *table[TABLE_SIZE] = {0};

    add_to_table(&table, "MALWARE1", "malware1.exe");
    add_to_table(&table, "MALWARE2", "malware2.exe");

    scan_file(table, "test.exe");

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            free(table[i]);
        }
    }

    return 0;
}