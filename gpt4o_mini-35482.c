//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 500
#define MAX_SENTENCES 100
#define HASH_SIZE 200

typedef struct WordFrequency {
    char word[MAX_WORD_LEN];
    int frequency;
    struct WordFrequency *next;
} WordFrequency;

typedef struct {
    WordFrequency *table[HASH_SIZE];
} HashTable;

// Function prototypes
unsigned int hash(const char *word);
void insert_word(HashTable *ht, const char *word);
int get_frequency(HashTable *ht, const char *word);
void clean_string(char *str);
void summarize_text(const char *filename);
void free_hash_table(HashTable *ht);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    summarize_text(argv[1]);
    return 0;
}

unsigned int hash(const char *word) {
    unsigned int hash = 0;
    while (*word) {
        hash = (hash << 5) + *word++;
    }
    return hash % HASH_SIZE;
}

void insert_word(HashTable *ht, const char *word) {
    unsigned int index = hash(word);
    WordFrequency *current = ht->table[index];
    
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->frequency++;
            return;
        }
        current = current->next;
    }

    WordFrequency *new_entry = (WordFrequency *)malloc(sizeof(WordFrequency));
    strcpy(new_entry->word, word);
    new_entry->frequency = 1;
    new_entry->next = ht->table[index];
    ht->table[index] = new_entry;
}

int get_frequency(HashTable *ht, const char *word) {
    unsigned int index = hash(word);
    WordFrequency *current = ht->table[index];
    
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return current->frequency;
        }
        current = current->next;
    }
    return 0;
}

void clean_string(char *str) {
    char *p = str;
    while (*p) {
        if (!isalnum((unsigned char)*p) && *p != ' ') {
            *p = ' ';
        }
        p++;
    }
}

void summarize_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }

    HashTable ht = {0};
    char line[MAX_SENTENCE_LEN];
    char *sentences[MAX_SENTENCES];
    int sentence_count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        clean_string(line);
        char *token = strtok(line, ".!?");
        while (token && sentence_count < MAX_SENTENCES) {
            sentences[sentence_count] = strdup(token);
            char *word = strtok(token, " ");
            while (word) {
                insert_word(&ht, word);
                word = strtok(NULL, " ");
            }
            sentence_count++;
            token = strtok(NULL, ".!?");
        }
    }
    fclose(file);

    // Determine the most frequent words
    printf("\nSummary of the text:\n\n");
    for (int i = 0; i < sentence_count; i++) {
        int importance = 0;
        char *word = strtok(sentences[i], " ");
        while (word) {
            importance += get_frequency(&ht, word);
            word = strtok(NULL, " ");
        }

        if (importance > 1) {  // Arbitrary threshold for importance
            printf("Sentence: %s\n", sentences[i]);
        }
        free(sentences[i]);  // Clean up dynamic memory for sentences
    }

    free_hash_table(&ht);
}

void free_hash_table(HashTable *ht) {
    for (int i = 0; i < HASH_SIZE; i++) {
        WordFrequency *current = ht->table[i];
        while (current) {
            WordFrequency *to_free = current;
            current = current->next;
            free(to_free);
        }
        ht->table[i] = NULL;
    }
}