//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Define a structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function declarations
void process_file(const char *filename);
void to_lowercase(char *string);
int is_word_character(char c);
void update_word_frequency(WordFrequency *words, int *word_count, const char *word);
void print_word_frequencies(WordFrequency *words, int word_count);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);
    return 0;
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordFrequency words[MAX_WORDS];
    int word_count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n\r,.!?:;\"");
        while (token) {
            to_lowercase(token);
            if (is_word_character(token[0])) { // Check if the token is a valid word
                update_word_frequency(words, &word_count, token);
            }
            token = strtok(NULL, " \t\n\r,.!?:;\"");
        }
    }

    fclose(file);
    print_word_frequencies(words, word_count);
}

void to_lowercase(char *string) {
    for (int i = 0; string[i]; i++) {
        string[i] = tolower(string[i]);
    }
}

int is_word_character(char c) {
    return isalpha(c) || isdigit(c);
}

void update_word_frequency(WordFrequency *words, int *word_count, const char *word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    // If the word is new, add it to the list
    if (*word_count < MAX_WORDS) {
        strcpy(words[*word_count].word, word);
        words[*word_count].frequency = 1;
        (*word_count)++;
    } else {
        fprintf(stderr, "Maximum word limit reached. Some words may not be counted!\n");
    }
}

void print_word_frequencies(WordFrequency *words, int word_count) {
    printf("\nWord Frequency List:\n");
    printf("-------------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}