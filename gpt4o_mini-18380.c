//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold each word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordEntry;

// Function prototypes
void to_lower_case(char *str);
int add_or_increment(WordEntry *words, int *count, const char *new_word);
void print_word_frequencies(WordEntry *words, int count);
void free_memory(WordEntry *words);


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    WordEntry words[MAX_WORDS] = {0};
    int word_count = 0;

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        to_lower_case(word);
        if (add_or_increment(words, &word_count, word) < 0) {
            fprintf(stderr, "Error adding word: %s\n", word);
        }
    }

    fclose(file);
    print_word_frequencies(words, word_count);
    free_memory(words);

    return 0;
}

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int add_or_increment(WordEntry *words, int *count, const char *new_word) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].frequency++;
            return 0;
        }
    }

    if (*count < MAX_WORDS) {
        strcpy(words[*count].word, new_word);
        words[*count].frequency = 1;
        (*count)++;
        return 0;
    }

    return -1; // No space left for new word
}

void print_word_frequencies(WordEntry *words, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                WordEntry temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    printf("Word Frequencies:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

void free_memory(WordEntry *words) {
    // Currently we aren't dynamically allocating memory, this function is here for future use or expansion.
    // If dynamic allocation was used (e.g., for words), one would free it here.
}