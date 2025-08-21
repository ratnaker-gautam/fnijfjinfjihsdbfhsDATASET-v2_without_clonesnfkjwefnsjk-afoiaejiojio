//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

typedef struct {
    int key;
    size_t size;
} Element;

typedef struct {
    Element* data;
    size_t capacity;
    size_t size;
} HashTable;

HashTable* create_hash_table() {
    HashTable* table = calloc(1, sizeof(HashTable));
    if (!table) {
        perror("Failed to allocate memory for hash table");
        return NULL;
    }

    table->capacity = TABLE_SIZE;
    table->size = 0;
    table->data = calloc(TABLE_SIZE, sizeof(Element));
    if (!table->data) {
        perror("Failed to allocate memory for hash table data");
        free(table);
        return NULL;
    }

    return table;
}

size_t hash_function(int key) {
    return (size_t) (key % TABLE_SIZE);
}

void resize_hash_table(HashTable* table) {
    size_t old_capacity = table->capacity;
    table->capacity *= 2;

    Element* new_data = realloc(table->data, TABLE_SIZE * sizeof(Element));
    if (!new_data) {
        perror("Failed to allocate memory for new hash table data");
        table->capacity = old_capacity;
        return;
    }

    table->data = new_data;
}

void put(HashTable* table, int key, size_t size) {
    size_t index = hash_function(key);

    if (table->data[index].key != -1) {
        if (table->size >= table->capacity * 0.7) {
            resize_hash_table(table);
            put(table, key, size);
            return;
        }

        while (table->data[index].key != -1 && table->data[index].key < key) {
            index++;
        }

        for (size_t i = index; i < table->size; i++) {
            if (table->data[i].key == key) {
                table->data[i].size = size;
                return;
            }
        }

        table->size++;
        table->data[index].key = key;
        table->data[index].size = size;
    } else {
        table->size++;
        table->data[index].key = key;
        table->data[index].size = size;
    }
}

Element* get(HashTable* table, int key) {
    size_t index = hash_function(key);

    if (table->data[index].key == -1) {
        return NULL;
    }

    while (table->data[index].key != key) {
        index++;

        if (table->data[index].key == -1) {
            return NULL;
        }
    }

    return &table->data[index];
}

void bucket_sort(int* array, size_t size) {
    HashTable* table = create_hash_table();

    for (size_t i = 0; i < size; i++) {
        put(table, array[i], sizeof(int));
    }

    size_t index = 0;
    for (size_t i = 0; i < TABLE_SIZE; i++) {
        if (table->data[i].key == -1) {
            continue;
        }

        int value = table->data[i].key;
        printf("%d ", value);
        array[index++] = value;
    }

    free(table->data);
    free(table);
}

int main() {
    int array[] = { 4, 2, 9, 6, 1, 7, 3, 8, 5 };
    size_t size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted array: ");
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    printf("\nSorted array: ");
    bucket_sort(array, size);

    return 0;
}