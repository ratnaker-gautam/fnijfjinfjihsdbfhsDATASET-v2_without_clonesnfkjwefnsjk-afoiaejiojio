//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_UNIQUE_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_punctuation(char c) {
    return ispunct(c) || isspace(c);
}

int find_word(WordCount* words, int word_count, char* word) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount* words, int* word_count, char* word) {
    int index = find_word(words, *word_count, word);
    if (index != -1) {
        words[index].count++;
    } else {
        strcpy(words[*word_count].word, word);
        words[*word_count].count = 1;
        (*word_count)++;
    }
}

void count_unique_words(char* input, WordCount* words, int* word_count) {
    char* token = strtok(input, " ");
    char sanitized_word[MAX_WORD_LENGTH];
    
    while (token != NULL) {
        int j = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            if (!is_punctuation(token[i])) {
                sanitized_word[j++] = token[i];
            }
        }
        sanitized_word[j] = '\0';
        
        if (strlen(sanitized_word) > 0) {
            to_lowercase(sanitized_word);
            add_word(words, word_count, sanitized_word);
        }
        token = strtok(NULL, " ");
    }
}

void display_counts(WordCount* words, int word_count) {
    printf("\nUnique word counts:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input_text[2048];
    WordCount unique_words[MAX_UNIQUE_WORDS];
    int word_count = 0;

    printf("Enter a block of text to analyze (max 2048 characters):\n");
    fgets(input_text, sizeof(input_text), stdin);
    
    // Process to count unique words
    count_unique_words(input_text, unique_words, &word_count);
    
    // Display results
    display_counts(unique_words, word_count);
    
    return 0;
}