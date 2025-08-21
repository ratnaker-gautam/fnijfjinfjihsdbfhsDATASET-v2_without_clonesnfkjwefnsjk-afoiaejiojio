//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold words and their respective counts
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (char *p = str; *p; ++p) {
        *p = tolower((unsigned char)*p);
    }
}

// Function to compare words for qsort
int compare(const void *a, const void *b) {
    return strcmp((*(WordCount **)a)->word, (*(WordCount **)b)->word);
}

// Function to display word frequencies
void display_word_frequencies(WordCount *words, int word_count) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    WordCount words[MAX_WORDS] = {0};
    int word_count = 0;
    char input[1024];

    printf("Welcome to the Enchanted Word Frequency Counter!\n");
    printf("Enter a text (type 'END' on a new line to finish):\n");

    // Reading input until 'END' is encountered
    while (1) {
        fgets(input, sizeof(input), stdin);

        // If user types 'END', break the loop
        if (strncmp(input, "END", 3) == 0 && (input[3] == '\n' || input[3] == '\0')) {
            break;
        }

        // Split the input into words
        char *token = strtok(input, " \n\t.,;:!?\"'()[]{}");
        while (token != NULL) {
            to_lowercase(token);

            // Check if the word is already counted
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If it's a new word, add it to the array
            if (!found && word_count < MAX_WORDS) {
                strncpy(words[word_count].word, token, MAX_WORD_LENGTH - 1);
                words[word_count].word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
                words[word_count].count = 1;
                word_count++;
            }

            token = strtok(NULL, " \n\t.,;:!?\"'()[]{}");
        }
    }

    // Sort words by their names
    qsort(words, word_count, sizeof(WordCount), compare);

    // Display the word frequencies
    display_word_frequencies(words, word_count);

    printf("\nThank you for using the Enchanted Word Frequency Counter! ✨\n");
    return 0;
}