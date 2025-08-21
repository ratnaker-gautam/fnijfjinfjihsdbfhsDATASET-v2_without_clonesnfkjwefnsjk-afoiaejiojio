//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple hash function to convert a string to a number
unsigned int hash(char *str) {
    unsigned int h = 0;
    while (*str != '\0') {
        h = (h << 5) - h + *str++;
    }
    return h;
}

// A linked list node to store a word and its count
struct node {
    char *word;
    int count;
    struct node *next;
};

// A hash table to store the word counts
struct hash_table {
    struct node **buckets;
    int size;
};

// Create a new hash table
struct hash_table *create_hash_table(int size) {
    struct hash_table *table = malloc(sizeof(struct hash_table));
    if (table == NULL) {
        return NULL;
    }
    table->buckets = malloc(sizeof(struct node *) * size);
    if (table->buckets == NULL) {
        free(table);
        return NULL;
    }
    table->size = size;
    for (int i = 0; i < size; i++) {
        table->buckets[i] = NULL;
    }
    return table;
}

// Destroy a hash table
void destroy_hash_table(struct hash_table *table) {
    for (int i = 0; i < table->size; i++) {
        struct node *node = table->buckets[i];
        while (node != NULL) {
            struct node *next = node->next;
            free(node->word);
            free(node);
            node = next;
        }
    }
    free(table->buckets);
    free(table);
}

// Insert a word into a hash table
void insert_word(struct hash_table *table, char *word) {
    unsigned int bucket = hash(word) % table->size;
    struct node *node = table->buckets[bucket];
    while (node != NULL) {
        if (strcmp(node->word, word) == 0) {
            node->count++;
            return;
        }
        node = node->next;
    }
    node = malloc(sizeof(struct node));
    if (node == NULL) {
        return;
    }
    node->word = strdup(word);
    node->count = 1;
    node->next = table->buckets[bucket];
    table->buckets[bucket] = node;
}

// Print the words in a hash table
void print_hash_table(struct hash_table *table) {
    for (int i = 0; i < table->size; i++) {
        struct node *node = table->buckets[i];
        while (node != NULL) {
            printf("%s: %d\n", node->word, node->count);
            node = node->next;
        }
    }
}

// Count the number of words in a file
int count_words(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }
    int count = 0;
    char word[1024];
    while (fscanf(file, "%s", word) != EOF) {
        count++;
    }
    fclose(file);
    return count;
}

// Read a file into a hash table
struct hash_table *read_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }
    int size = count_words(filename);
    struct hash_table *table = create_hash_table(size);
    if (table == NULL) {
        fclose(file);
        return NULL;
    }
    char word[1024];
    while (fscanf(file, "%s", word) != EOF) {
        insert_word(table, word);
    }
    fclose(file);
    return table;
}

// The main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }
    struct hash_table *table = read_file(argv[1]);
    if (table == NULL) {
        fprintf(stderr, "Error reading file\n");
        return 1;
    }
    print_hash_table(table);
    destroy_hash_table(table);
    return 0;
}