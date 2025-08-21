//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Custom hash function that generates a 16-bit fingerprint of a string
uint16_t hash(const char *str) {
    uint16_t h = 0;
    size_t i;
    for (i = 0; i < strlen(str); i++) {
        h = h * 131 + (uint8_t)str[i];
    }
    return h;
}

// A hash table entry
struct entry {
    char *key;
    uint16_t hash;
    void *value;
};

// A hash table
struct hash_table {
    struct entry *entries;
    size_t size;
    size_t count;
};

// Create a new hash table
struct hash_table *hash_table_create(size_t size) {
    struct hash_table *table = malloc(sizeof(struct hash_table));
    if (!table) return NULL;

    table->size = size;
    table->count = 0;
    table->entries = malloc(sizeof(struct entry) * size);
    if (!table->entries) {
        free(table);
        return NULL;
    }

    memset(table->entries, 0, sizeof(struct entry) * size);

    return table;
}

// Destroy a hash table
void hash_table_destroy(struct hash_table *table) {
    if (!table) return;

    for (size_t i = 0; i < table->size; i++) {
        if (table->entries[i].key) free(table->entries[i].key);
    }

    free(table->entries);
    free(table);
}

// Insert a key-value pair into a hash table
int hash_table_insert(struct hash_table *table, const char *key, void *value) {
    if (!table) return -1;

    // Calculate the hash of the key
    uint16_t h = hash(key);

    // Find an empty slot in the hash table
    size_t i = h % table->size;
    while (table->entries[i].key) {
        i = (i + 1) % table->size;
    }

    // Insert the key-value pair into the hash table
    table->entries[i].key = strdup(key);
    table->entries[i].hash = h;
    table->entries[i].value = value;

    table->count++;

    return 0;
}

// Get a value from a hash table
void *hash_table_get(struct hash_table *table, const char *key) {
    if (!table) return NULL;

    // Calculate the hash of the key
    uint16_t h = hash(key);

    // Find the key in the hash table
    size_t i = h % table->size;
    while (table->entries[i].key && strcmp(table->entries[i].key, key) != 0) {
        i = (i + 1) % table->size;
    }

    // Return the value associated with the key
    if (table->entries[i].key) {
        return table->entries[i].value;
    } else {
        return NULL;
    }
}

// Print a hash table
void hash_table_print(struct hash_table *table) {
    if (!table) return;

    for (size_t i = 0; i < table->size; i++) {
        if (table->entries[i].key) {
            printf("%s -> %p\n", table->entries[i].key, table->entries[i].value);
        }
    }
}

// Example usage
int main() {
    // Create a hash table
    struct hash_table *table = hash_table_create(100);

    // Insert some key-value pairs into the hash table
    hash_table_insert(table, "foo", (void *)1);
    hash_table_insert(table, "bar", (void *)2);
    hash_table_insert(table, "baz", (void *)3);

    // Get a value from the hash table
    void *value = hash_table_get(table, "bar");

    // Print the hash table
    hash_table_print(table);

    // Destroy the hash table
    hash_table_destroy(table);

    return 0;
}