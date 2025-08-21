//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Custom hash table
typedef struct node {
    char *word;
    struct node *next;
} node_t;

typedef struct hash_table {
    node_t **table;
    int size;
} hash_table_t;

// Hash table functions
hash_table_t *create_hash_table(int size) {
    hash_table_t *hash_table = malloc(sizeof(hash_table_t));

    if (!hash_table) {
        return NULL;
    }

    hash_table->table = malloc(sizeof(node_t *) * size);

    if (!hash_table->table) {
        free(hash_table);
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        hash_table->table[i] = NULL;
    }

    hash_table->size = size;

    return hash_table;
}

void insert_word(hash_table_t *hash_table, char *word) {
    int index = hash_function(word, hash_table->size);

    node_t *new_node = malloc(sizeof(node_t));

    if (!new_node) {
        return;
    }

    new_node->word = strdup(word);
    new_node->next = hash_table->table[index];

    hash_table->table[index] = new_node;
}

int hash_function(char *word, int size) {
    int hash_value = 0;

    for (int i = 0; i < strlen(word); i++) {
        hash_value += tolower(word[i]);
    }

    return hash_value % size;
}

int search_word(hash_table_t *hash_table, char *word) {
    int index = hash_function(word, hash_table->size);

    node_t *current = hash_table->table[index];

    while (current) {
        if (!strcmp(current->word, word)) {
            return 1;
        }

        current = current->next;
    }

    return 0;
}

void destroy_hash_table(hash_table_t *hash_table) {
    for (int i = 0; i < hash_table->size; i++) {
        node_t *current = hash_table->table[i];

        while (current) {
            node_t *next = current->next;
            free(current->word);
            free(current);
            current = next;
        }
    }

    free(hash_table->table);
    free(hash_table);
}

// Spell checker functions
int check_spelling(char *word, hash_table_t *dictionary) {
    return search_word(dictionary, word);
}

void suggest_corrections(char *word, hash_table_t *dictionary) {
    // TODO: Implement this function
}

// Main function
int main(int argc, char **argv) {
    // Create a dictionary
    hash_table_t *dictionary = create_hash_table(10000);

    if (!dictionary) {
        fprintf(stderr, "Error creating dictionary\n");
        return 1;
    }

    // Load words from a file
    FILE *dictionary_file = fopen("dictionary.txt", "r");

    if (!dictionary_file) {
        fprintf(stderr, "Error opening dictionary file\n");
        destroy_hash_table(dictionary);
        return 1;
    }

    char word[100];

    while (fscanf(dictionary_file, "%s", word) != EOF) {
        insert_word(dictionary, word);
    }

    fclose(dictionary_file);

    // Get words from user
    char input[100];

    while (1) {
        printf("Enter a word: ");
        scanf("%s", input);

        if (!strcmp(input, "quit")) {
            break;
        }

        // Check spelling
        int correct = check_spelling(input, dictionary);

        if (correct) {
            printf("The word '%s' is spelled correctly\n", input);
        } else {
            printf("The word '%s' is spelled incorrectly\n", input);
            suggest_corrections(input, dictionary);
        }
    }

    // Destroy dictionary
    destroy_hash_table(dictionary);

    return 0;
}