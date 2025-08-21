//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MAX_SUMMARY_LENGTH 256
#define MAX_WORDS 100

typedef struct {
    char word[50];
    int frequency;
} WordFreq;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char c) {
    return isalnum(c) || c == '\'';
}

void extract_words(char *str, WordFreq *word_freqs, int *total_words) {
    char *token;
    char *delimiter = " ,.!?;:\n\r";
    
    token = strtok(str, delimiter);
    while (token != NULL) {
        to_lowercase(token);

        // Check if the word is already in the array
        int found = 0;
        for (int i = 0; i < *total_words; i++) {
            if (strcmp(word_freqs[i].word, token) == 0) {
                word_freqs[i].frequency++;
                found = 1;
                break;
            }
        }

        // If it is a new word, add it to the array
        if (!found && *total_words < MAX_WORDS) {
            strcpy(word_freqs[*total_words].word, token);
            word_freqs[*total_words].frequency = 1;
            (*total_words)++;
        }

        token = strtok(NULL, delimiter);
    }
}

int compare(const void *a, const void *b) {
    return ((WordFreq*)b)->frequency - ((WordFreq*)a)->frequency;
}

void generate_summary(WordFreq *word_freqs, int total_words, char *summary) {
    int length = 0;
    for (int i = 0; i < total_words && length < MAX_SUMMARY_LENGTH; i++) {
        if (length + strlen(word_freqs[i].word) + 1 < MAX_SUMMARY_LENGTH) {
            if (length > 0) {
                summary[length++] = ' ';
            }
            strcpy(&summary[length], word_freqs[i].word);
            length += strlen(word_freqs[i].word);
        } else {
            break;
        }
    }
    summary[length] = '\0';
}

int main() {
    char input[MAX_INPUT_SIZE];
    WordFreq word_freqs[MAX_WORDS];
    int total_words = 0;
    char summary[MAX_SUMMARY_LENGTH];

    printf("Welcome to the Mind-Bending C Text Summarizer!\n");
    printf("Please enter your text (press Ctrl+D to end input):\n");

    size_t input_len = 0;
    
    // Read input until EOF
    while (fgets(input + input_len, MAX_INPUT_SIZE - input_len, stdin) != NULL) {
        input_len += strlen(input + input_len);
    }

    extract_words(input, word_freqs, &total_words);
    qsort(word_freqs, total_words, sizeof(WordFreq), compare);
    
    generate_summary(word_freqs, total_words, summary);

    printf("\nHere is your mind-bending summary:\n");
    printf("%s\n", summary);

    return 0;
}