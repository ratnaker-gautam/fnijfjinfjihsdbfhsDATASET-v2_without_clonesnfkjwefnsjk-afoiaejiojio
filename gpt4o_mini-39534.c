//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

// Structure to hold a word and its frequency count
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

// Function declarations
void to_lower_case(char *str);
int is_word_char(char c);
void process_file(const char *filename);
void print_word_counts(WordCount *wordCounts, int uniqueWords);

int main(int argc, char *argv[]) {
    // Check if user provided a filename as an argument
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Process the provided file
    process_file(argv[1]);

    return 0;
}

// Convert a string to lower case
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Check if a character is valid for a word
int is_word_char(char c) {
    return isalpha(c) || c == '\''; // Only allow alphabetic characters or apostrophes
}

// Process the given file to count word frequencies
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordCount wordCounts[MAX_WORDS];
    int uniqueWords = 0;
    char currentWord[MAX_WORD_LEN];
    int charIndex = 0;

    // Read characters from the file
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (is_word_char(ch)) {
           	currentWord[charIndex++] = ch; // Add char to current word
        } else {
            if (charIndex > 0) {
                currentWord[charIndex] = '\0'; // Null-terminate the current word
                to_lower_case(currentWord); // Convert it to lower case

                // Check if the word is already in the list
                int found = 0;
                for (int i = 0; i < uniqueWords; i++) {
                    if (strcmp(wordCounts[i].word, currentWord) == 0) {
                        wordCounts[i].count++;
                        found = 1;
                        break;
                    }
                }

                // If not found, add new word to the list
                if (!found && uniqueWords < MAX_WORDS) {
                    strcpy(wordCounts[uniqueWords].word, currentWord);
                    wordCounts[uniqueWords].count = 1;
                    uniqueWords++;
                }

                charIndex = 0; // Reset for the next word
            }
        }
    }

    // Handle the last word if the file doesn't end with a non-word character
    if (charIndex > 0) {
        currentWord[charIndex] = '\0';
        to_lower_case(currentWord);
        int found = 0;
        for (int i = 0; i < uniqueWords; i++) {
            if (strcmp(wordCounts[i].word, currentWord) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        if (!found && uniqueWords < MAX_WORDS) {
            strcpy(wordCounts[uniqueWords].word, currentWord);
            wordCounts[uniqueWords].count = 1;
            uniqueWords++;
        }
    }

    fclose(file);

    // Print the word frequencies
    print_word_counts(wordCounts, uniqueWords);
}

// Print the word counts in a nice format
void print_word_counts(WordCount *wordCounts, int uniqueWords) {
    printf("\nWord Frequency Counts:\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}