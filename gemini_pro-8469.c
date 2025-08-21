//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom hash function
unsigned int hash(const char *str) {
    unsigned int h = 0;
    while (*str) {
        h = h * 31 + *str++;
    }
    return h;
}

// Linked list node
typedef struct node {
    char *key;
    int value;
    struct node *next;
} node_t;

// Hash table
typedef struct hash_table {
    node_t **buckets;
    unsigned int size;
} hash_table_t;

// Create a new hash table
hash_table_t *hash_table_new(unsigned int size) {
    hash_table_t *ht = malloc(sizeof(hash_table_t));
    if (ht == NULL) {
        return NULL;
    }
    ht->buckets = calloc(size, sizeof(node_t *));
    if (ht->buckets == NULL) {
        free(ht);
        return NULL;
    }
    ht->size = size;
    return ht;
}

// Destroy a hash table
void hash_table_destroy(hash_table_t *ht) {
    for (unsigned int i = 0; i < ht->size; i++) {
        node_t *node = ht->buckets[i];
        while (node) {
            node_t *next = node->next;
            free(node->key);
            free(node);
            node = next;
        }
    }
    free(ht->buckets);
    free(ht);
}

// Insert a key-value pair into a hash table
int hash_table_insert(hash_table_t *ht, const char *key, int value) {
    unsigned int h = hash(key) % ht->size;
    node_t *node = malloc(sizeof(node_t));
    if (node == NULL) {
        return -1;
    }
    node->key = strdup(key);
    if (node->key == NULL) {
        free(node);
        return -1;
    }
    node->value = value;
    node->next = ht->buckets[h];
    ht->buckets[h] = node;
    return 0;
}

// Get the value associated with a key from a hash table
int hash_table_get(hash_table_t *ht, const char *key) {
    unsigned int h = hash(key) % ht->size;
    node_t *node = ht->buckets[h];
    while (node) {
        if (strcmp(node->key, key) == 0) {
            return node->value;
        }
        node = node->next;
    }
    return -1;
}

// Print the contents of a hash table
void hash_table_print(hash_table_t *ht) {
    for (unsigned int i = 0; i < ht->size; i++) {
        node_t *node = ht->buckets[i];
        while (node) {
            printf("%s: %d\n", node->key, node->value);
            node = node->next;
        }
    }
}

// Count the frequency of words in a file
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a new hash table
    hash_table_t *ht = hash_table_new(100);
    if (ht == NULL) {
        fprintf(stderr, "Error: could not create hash table\n");
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", argv[1]);
        hash_table_destroy(ht);
        return EXIT_FAILURE;
    }

    // Read the file line by line
    char buf[1024];
    while (fgets(buf, sizeof(buf), fp)) {
        // Tokenize the line into words
        char *token = strtok(buf, " ");
        while (token) {
            // Convert the word to lowercase
            for (char *c = token; *c; c++) {
                *c = tolower(*c);
            }

            // Insert the word into the hash table
            int count = hash_table_get(ht, token);
            hash_table_insert(ht, token, count + 1);

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(fp);

    // Print the contents of the hash table
    hash_table_print(ht);

    // Destroy the hash table
    hash_table_destroy(ht);

    return EXIT_SUCCESS;
}