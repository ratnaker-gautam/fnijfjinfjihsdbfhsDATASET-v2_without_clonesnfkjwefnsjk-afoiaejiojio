//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUMMARY_LENGTH 5
#define MAX_WORD_LENGTH 50
#define HASH_TABLE_SIZE 100

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
    struct WordCount *next;
} WordCount;

typedef struct HashTable {
    WordCount *table[HASH_TABLE_SIZE];
} HashTable;

unsigned int hash(const char *word) {
    unsigned int hash_value = 0;
    while (*word) {
        hash_value = (hash_value << 5) + *word++; // Simple hash function
    }
    return hash_value % HASH_TABLE_SIZE;
}

void insert_word(HashTable *hash_table, const char *word) {
    unsigned int index = hash(word);
    WordCount *current = hash_table->table[index];

    while (current) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        }
        current = current->next;
    }
    
    // Create new word entry
    WordCount *new_word_count = (WordCount *)malloc(sizeof(WordCount));
    strcpy(new_word_count->word, word);
    new_word_count->count = 1;
    new_word_count->next = hash_table->table[index];
    hash_table->table[index] = new_word_count;
}

void free_hash_table(HashTable *hash_table) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        WordCount *current = hash_table->table[i];
        while (current) {
            WordCount *temp = current;
            current = current->next;
            free(temp);
        }
    }
}

int compare(const void *a, const void *b) {
    return (*(WordCount **)b)->count - (*(WordCount **)a)->count;
}

void summarize_text(const char *text, HashTable *hash_table) {
    char buffer[MAX_LINE_LENGTH];
    char *word;

    FILE *fp = fmemopen((void *)text, strlen(text), "r");
    if (!fp) {
        perror("fmemopen");
        return;
    }

    while (fgets(buffer, sizeof(buffer), fp)) {
        word = strtok(buffer, " \n");
        while (word) {
            if (strlen(word) > 0) {
                insert_word(hash_table, word);
            }
            word = strtok(NULL, " \n");
        }
    }
    fclose(fp);
}

void print_summary(HashTable *hash_table) {
    WordCount *word_counts[HASH_TABLE_SIZE];
    int count = 0;

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        WordCount *current = hash_table->table[i];
        while (current) {
            word_counts[count++] = current;
            current = current->next;
        }
    }

    qsort(word_counts, count, sizeof(WordCount *), compare);

    printf("Top %d words:\n", MAX_SUMMARY_LENGTH);
    for (int i = 0; i < MAX_SUMMARY_LENGTH && i < count; i++) {
        printf("%s: %d\n", word_counts[i]->word, word_counts[i]->count);
    }
}

int main() {
    const char *text = 
        "Natural language processing (NLP) is a field of artificial intelligence "
        "that focuses on the interaction between computers and humans through natural language. "
        "The ultimate objective of NLP is to enable computers to understand, interpret, "
        "and generate human language in a valuable way. Applications of NLP include "
        "speech recognition, sentiment analysis, and language translation.";

    HashTable hash_table = {0};

    summarize_text(text, &hash_table);
    print_summary(&hash_table);
    free_hash_table(&hash_table);

    return 0;
}