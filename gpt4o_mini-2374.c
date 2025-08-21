//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Struct to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordCount;

// Function declarations
void to_lower_case(char *str);
int is_word_character(char c);
void count_word_frequencies(const char *filename, WordCount *wordCounts, int *wordCountSize);
void sort_word_counts(WordCount *wordCounts, int wordCountSize);
void print_word_counts(const WordCount *wordCounts, int wordCountSize);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;

    // Count word frequencies from the specified file
    count_word_frequencies(argv[1], wordCounts, &wordCountSize);

    // Sort the word counts in descending order
    sort_word_counts(wordCounts, wordCountSize);

    // Print the word frequencies
    print_word_counts(wordCounts, wordCountSize);

    return EXIT_SUCCESS;
}

// Convert a string to lowercase
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Determine if a character is part of a word (alphanumeric)
int is_word_character(char c) {
    return isalnum((unsigned char)c) || c == '\'';
}

// Count the frequencies of words in a file
void count_word_frequencies(const char *filename, WordCount *wordCounts, int *wordCountSize) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char currentWord[MAX_WORD_LENGTH];
    int index = 0;
    int wordLength = 0;

    while (1) {
        char c = fgetc(file);
        if (feof(file)) {
            if (wordLength > 0) { // We reached the end of the file and are still in a word
                currentWord[wordLength] = '\0';
                to_lower_case(currentWord);
                // Insert or increment the word count
                int found = 0;
                for (int i = 0; i < index; i++) {
                    if (strcmp(wordCounts[i].word, currentWord) == 0) {
                        wordCounts[i].frequency++;
                        found = 1;
                        break;
                    }
                }
                if (!found && index < MAX_WORDS) {
                    strcpy(wordCounts[index].word, currentWord);
                    wordCounts[index].frequency = 1;
                    index++;
                }
            }
            break;
        }

        if (is_word_character(c)) {
            currentWord[wordLength++] = c; // Add character to the current word
        } else {
            if (wordLength > 0) { // We have finished reading a word
                currentWord[wordLength] = '\0';
                to_lower_case(currentWord);
                // Insert or increment the word count
                int found = 0;
                for (int i = 0; i < index; i++) {
                    if (strcmp(wordCounts[i].word, currentWord) == 0) {
                        wordCounts[i].frequency++;
                        found = 1;
                        break;
                    }
                }
                if (!found && index < MAX_WORDS) {
                    strcpy(wordCounts[index].word, currentWord);
                    wordCounts[index].frequency = 1;
                    index++;
                }
                wordLength = 0; // Reset for new word
            }
        }
    }

    fclose(file);
    *wordCountSize = index; // Update the size of counted words
}

// Sort word counts in descending order of frequency
void sort_word_counts(WordCount *wordCounts, int wordCountSize) {
    for (int i = 0; i < wordCountSize - 1; i++) {
        for (int j = 0; j < wordCountSize - i - 1; j++) {
            if (wordCounts[j].frequency < wordCounts[j + 1].frequency) {
                WordCount temp = wordCounts[j];
                wordCounts[j] = wordCounts[j + 1];
                wordCounts[j + 1] = temp;
            }
        }
    }
}

// Print the word frequencies
void print_word_counts(const WordCount *wordCounts, int wordCountSize) {
    printf("Word Frequency:\n");
    for (int i = 0; i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
}