//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100

// Function to count words in a given line of text
int count_words(const char *line) {
    int count = 0;
    const char *p = line;

    while (*p) {
        while (*p && (*p == ' ' || *p == '\t')) {
            p++;
        }

        if (*p) {
            count++;
            while (*p && (*p != ' ' && *p != '\t' && *p != '\n')) {
                p++;
            }
        }
    }

    return count;
}

// Function to tokenize a line into words
void tokenize_line(const char *line, char words[MAX_WORDS][MAX_WORD_LENGTH], int *word_count) {
    const char *p = line;
    *word_count = 0;

    while (*p) {
        while (*p && (*p == ' ' || *p == '\t')) {
            p++;
        }

        if (*p) {
            int length = 0;
            while (*p && (*p != ' ' && *p != '\t' && *p != '\n')) {
                if (length < MAX_WORD_LENGTH - 1) {
                    words[*word_count][length++] = *p;
                }
                p++;
            }
            words[*word_count][length] = '\0'; // Null-terminate the word
            (*word_count)++;
        }
    }
}

// Function to find and print words with more than a specified length
void find_long_words(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count, int min_length) {
    printf("Words longer than %d characters:\n", min_length);
    for (int i = 0; i < word_count; i++) {
        if (strlen(words[i]) > min_length) {
            printf("%s\n", words[i]);
        }
    }
}

// Function to find and count the frequency of words
void find_word_frequencies(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    int frequencies[MAX_WORDS] = {0};
    for (int i = 0; i < word_count; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i]++;
            }
        }
    }

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        if (frequencies[i] >= 0) {
            printf("%s: %d\n", words[i], frequencies[i] + 1); // plus one for the original count
            for (int j = i + 1; j < word_count; j++) {
                if (strcmp(words[i], words[j]) == 0) {
                    frequencies[j] = -1; // mark as counted
                }
            }
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count;

    // Open the text file
    if ((file = fopen("test.txt", "r")) == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return EXIT_FAILURE;
    }

    printf("Processing file...\n");
    
    while (fgets(line, sizeof(line), file)) {
        // Count and tokenize the words in the line
        int line_word_count = count_words(line);
        tokenize_line(line, words, &line_word_count);
        
        // Process long words
        find_long_words(words, line_word_count, 5);
        
        // Find word frequencies
        find_word_frequencies(words, line_word_count);
    }

    fclose(file);
    return EXIT_SUCCESS;
}