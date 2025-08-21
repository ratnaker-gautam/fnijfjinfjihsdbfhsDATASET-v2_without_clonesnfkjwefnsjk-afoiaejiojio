//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SIZE 100

typedef struct {
    int key;
    int value;
} Index;

typedef struct {
    Index index[MAX_SIZE];
    int size;
} IndexTable;

void create_table(IndexTable* table) {
    table->size = 0;
}

int search_table(IndexTable* table, int key) {
    int i;
    for(i=0; i<table->size; i++) {
        if(table->index[i].key == key) {
            return table->index[i].value;
        }
    }
    return -1;
}

void insert_table(IndexTable* table, int key, int value) {
    if(table->size == MAX_SIZE) {
        printf("Table is full\n");
        return;
    }
    table->index[table->size].key = key;
    table->index[table->size].value = value;
    table->size++;
}

void delete_table(IndexTable* table, int key) {
    int i;
    for(i=0; i<table->size; i++) {
        if(table->index[i].key == key) {
            table->size--;
            for(; i<table->size; i++) {
                table->index[i] = table->index[i+1];
            }
            break;
        }
    }
}

void print_table(IndexTable* table) {
    int i;
    for(i=0; i<table->size; i++) {
        printf("%d %d\n", table->index[i].key, table->index[i].value);
    }
}

int main() {
    IndexTable table;
    create_table(&table);
    insert_table(&table, 1, 10);
    insert_table(&table, 2, 20);
    insert_table(&table, 3, 30);
    print_table(&table);
    printf("%d\n", search_table(&table, 2));
    delete_table(&table, 2);
    print_table(&table);
    return 0;
}