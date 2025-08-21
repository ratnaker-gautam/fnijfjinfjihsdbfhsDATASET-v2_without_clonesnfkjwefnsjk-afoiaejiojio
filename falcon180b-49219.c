//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_TABLE_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int value;
} table_entry;

table_entry table[MAX_TABLE_SIZE];
int num_entries = 0;

void create_table() {
    num_entries = 0;
}

void insert_entry(char* key, int value) {
    if (num_entries >= MAX_TABLE_SIZE) {
        printf("Table is full!\n");
        return;
    }

    table_entry new_entry;
    strcpy(new_entry.key, key);
    new_entry.value = value;

    table[num_entries++] = new_entry;
}

void delete_entry(char* key) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(table[i].key, key) == 0) {
            memmove(&table[i], &table[i+1], sizeof(table_entry) * (num_entries - i - 1));
            num_entries--;
            break;
        }
    }
}

int search_entry(char* key) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(table[i].key, key) == 0) {
            return table[i].value;
        }
    }

    return -1;
}

void print_table() {
    int i;

    for (i = 0; i < num_entries; i++) {
        printf("%s -> %d\n", table[i].key, table[i].value);
    }
}

int main() {
    create_table();

    insert_entry("apple", 10);
    insert_entry("banana", 20);
    insert_entry("cherry", 30);

    print_table();

    delete_entry("banana");

    print_table();

    int value = search_entry("cherry");
    printf("Value of cherry: %d\n", value);

    return 0;
}