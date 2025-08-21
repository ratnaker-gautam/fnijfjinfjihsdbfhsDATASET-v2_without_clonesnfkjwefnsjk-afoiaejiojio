//LLAMA2-13B DATASET v1.0 Category: Game ; Style: future-proof
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define ARRAY_SIZE 1024

typedef struct {
    int8_t value;
    uint8_t index;
} entry_t;

typedef struct {
    entry_t entries[ARRAY_SIZE];
    uint8_t size;
} table_t;

void init_table(table_t* table) {
    memset(table, 0, sizeof(table_t));
}

void add_entry(table_t* table, int8_t value) {
    if (table->size == ARRAY_SIZE) {
        printf("Table is full! (%d/%d)\n", table->size, ARRAY_SIZE);
        return;
    }

    table->entries[table->size].value = value;
    table->entries[table->size].index = table->size;
    table->size++;
}

int8_t get_entry(table_t* table, uint8_t index) {
    if (index >= table->size) {
        printf("Index out of range! (%d/%d)\n", index, table->size);
        return -1;
    }

    return table->entries[index].value;
}

void print_table(table_t* table) {
    for (uint8_t i = 0; i < table->size; i++) {
        printf("%d -> %d\n", table->entries[i].index, table->entries[i].value);
    }
}

int main() {
    table_t table;
    init_table(&table);

    // Testing the add_entry function
    add_entry(&table, 1);
    add_entry(&table, 2);
    add_entry(&table, 3);
    add_entry(&table, 4);
    add_entry(&table, 5);

    // Testing the get_entry function
    printf("Getting entry at index 0...\n");
    int8_t value = get_entry(&table, 0);
    printf("Value at index 0: %d\n", value);

    printf("Getting entry at index 1...\n");
    value = get_entry(&table, 1);
    printf("Value at index 1: %d\n", value);

    printf("Getting entry at index 2...\n");
    value = get_entry(&table, 2);
    printf("Value at index 2: %d\n", value);

    printf("Getting entry at index 3...\n");
    value = get_entry(&table, 3);
    printf("Value at index 3: %d\n", value);

    printf("Getting entry at index 4...\n");
    value = get_entry(&table, 4);
    printf("Value at index 4: %d\n", value);

    // Testing the print_table function
    printf("Printing table...\n");
    print_table(&table);

    return 0;
}