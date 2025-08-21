//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
void reset_counts(int *lines, int *words, int *characters);
void count_words(FILE *file, int *lines, int *words, int *characters, char unique_words[][MAX_WORD_LENGTH], int *unique_count);
void add_unique_word(char unique_words[][MAX_WORD_LENGTH], int *unique_count, const char *word);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Excitement Alert! 🚨 Please provide a filename as an argument to count words!\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Oh no! 🚫 Cannot open the file '%s'. Please make sure it exists.\n", argv[1]);
        return 1;
    }

    int lines = 0, words = 0, characters = 0;
    char unique_words[MAX_WORDS][MAX_WORD_LENGTH];
    int unique_count = 0;

    reset_counts(&lines, &words, &characters);
    count_words(file, &lines, &words, &characters, unique_words, &unique_count);
    
    fclose(file);
    
    printf("\n✨ Word Count Results ✨\n");
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
    printf("Unique Words: %d\n", unique_count);
    printf("\nUnique Words List:\n");
    
    for(int i = 0; i < unique_count; i++) {
        printf(" - %s\n", unique_words[i]);
    }

    return 0;
}

void reset_counts(int *lines, int *words, int *characters) {
    *lines = 0;
    *words = 0;
    *characters = 0;
}

void count_words(FILE *file, int *lines, int *words, int *characters, char unique_words[][MAX_WORD_LENGTH], int *unique_count) {
    char word[MAX_WORD_LENGTH];
    int ch;
    int in_word = 0;
    
    while ((ch = fgetc(file)) != EOF) {
        (*characters)++;
        
        if (ch == '\n') {
            (*lines)++;
        }
        
        if (isspace(ch)) {
            if (in_word) {
                in_word = 0;
                (*words)++;
                word[0] = '\0'; // Reset word
                add_unique_word(unique_words, unique_count, word);
            }
        } else {
            in_word = 1;
            strncat(word, (char *)&ch, 1); // Append character to word
        }
    }

    // Check if last word has ended
    if (in_word) {
        (*words)++;
        add_unique_word(unique_words, unique_count, word);
    }
}

void add_unique_word(char unique_words[][MAX_WORD_LENGTH], int *unique_count, const char *word) {
    for (int i = 0; i < *unique_count; i++) {
        if (strcmp(unique_words[i], word) == 0) {
            return; // Word already exists
        }
    }

    if (*unique_count < MAX_WORDS) {
        strncpy(unique_words[*unique_count], word, MAX_WORD_LENGTH);
        unique_words[*unique_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        (*unique_count)++;
    } else {
        printf("🚨 Unique word limit reached! Can't add more unique words! 🚨\n");
    }
}