//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define INITIAL_CAPACITY 10

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record *data;
    int capacity;
    int size;
} Table;

Table *create_table() {
    Table *table = (Table *)malloc(sizeof(Table));
    table->data = (Record *)malloc(INITIAL_CAPACITY * sizeof(Record));
    table->capacity = INITIAL_CAPACITY;
    table->size = 0;
    return table;
}

int resize_table(Table *table) {
    table->capacity *= 2;
    Record *new_data = (Record *)malloc(table->capacity * sizeof(Record));
    memcpy(new_data, table->data, table->size * sizeof(Record));
    free(table->data);
    table->data = new_data;
    return 0;
}

int add_record(Table *table, char *key, char *value) {
    if (table->size >= table->capacity) {
        resize_table(table);
    }
    strcpy(table->data[table->size].key, key);
    strcpy(table->data[table->size].value, value);
    table->size++;
    return 0;
}

void print_table(Table *table) {
    for (int i = 0; i < table->size; i++) {
        printf("Key: %s, Value: %s\n", table->data[i].key, table->data[i].value);
    }
}

int main() {
    Table *table = create_table();
    int choice;
    do {
        printf("1. Add Record\n2. Print Table\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char key[MAX_KEY_SIZE];
            char value[MAX_VALUE_SIZE];
            printf("Enter Key: ");
            scanf("%s", key);
            printf("Enter Value: ");
            scanf("%s", value);
            add_record(table, key, value);
            break;
        case 2:
            print_table(table);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (1);
    return 0;
}