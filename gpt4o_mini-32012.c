//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int is_valid_character(char ch) {
    return isalnum(ch) || ch == '\'';
}

void process_file(const char *filename, WordCount wordCounts[], int *totalWords) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[256];
    int wordIndex = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token) {
            if (strlen(token) > 0) {
                // Process token to ignore punctuation
                char cleanedWord[MAX_WORD_LENGTH];
                int j = 0;
                for (int i = 0; token[i]; i++) {
                    if (is_valid_character(token[i])) {
                        cleanedWord[j++] = token[i];
                    }
                }
                cleanedWord[j] = '\0';
                to_lower_case(cleanedWord);

                // Check if the word is already counted
                int found = 0;
                for (int k = 0; k < wordIndex; k++) {
                    if (strcmp(wordCounts[k].word, cleanedWord) == 0) {
                        wordCounts[k].count++;
                        found = 1;
                        break;
                    }
                }

                // If the word is new, add it to the list
                if (!found && wordIndex < MAX_WORDS) {
                    strcpy(wordCounts[wordIndex].word, cleanedWord);
                    wordCounts[wordIndex].count = 1;
                    wordIndex++;
                }

                (*totalWords)++;
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
}

void print_word_frequencies(WordCount wordCounts[], int totalWords) {
    printf("Total words processed: %d\n", totalWords);
    printf("Word Frequencies:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    WordCount wordCounts[MAX_WORDS] = {0};
    int totalWords = 0;

    process_file(argv[1], wordCounts, &totalWords);
    print_word_frequencies(wordCounts, totalWords);

    return 0;
}