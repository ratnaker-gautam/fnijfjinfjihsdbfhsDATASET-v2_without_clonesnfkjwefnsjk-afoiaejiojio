//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LEN 100

// Function to read a text file and store its words in an array
int read_file(char *filename, char words[][MAX_LEN]) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Read the file line by line
    char line[MAX_LEN];
    int num_words = 0;
    while (fgets(line, MAX_LEN, fp) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Remove punctuation from the word
            int len = strlen(token);
            for (int i = 0; i < len; i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }

            // Add the word to the array
            if (strlen(token) > 0) {
                strcpy(words[num_words], token);
                num_words++;
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(fp);

    return num_words;
}

// Function to sort the words in the array
void sort_words(char words[][MAX_LEN], int num_words) {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char temp[MAX_LEN];
                strcpy(temp, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp);
            }
        }
    }
}

// Function to remove duplicate words from the array
int remove_duplicates(char words[][MAX_LEN], int num_words) {
    int new_num_words = 0;
    for (int i = 0; i < num_words; i++) {
        if (i == 0 || strcmp(words[i], words[i - 1]) != 0) {
            strcpy(words[new_num_words], words[i]);
            new_num_words++;
        }
    }
    return new_num_words;
}

// Function to summarize the text
void summarize_text(char words[][MAX_LEN], int num_words) {
    // Find the most frequent words
    int frequencies[num_words];
    for (int i = 0; i < num_words; i++) {
        frequencies[i] = 0;
    }
    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i]++;
            }
        }
    }

    // Sort the words by frequency
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (frequencies[i] < frequencies[j]) {
                int temp = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp;
                char temp_word[MAX_LEN];
                strcpy(temp_word, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp_word);
            }
        }
    }

    // Print the most frequent words
    printf("Summary:\n");
    for (int i = 0; i < 10; i++) {
        printf("%s (%d)\n", words[i], frequencies[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    // Read the file
    char words[MAX_WORDS][MAX_LEN];
    int num_words = read_file(argv[1], words);
    if (num_words == -1) {
        return -1;
    }

    // Sort the words
    sort_words(words, num_words);

    // Remove duplicate words
    num_words = remove_duplicates(words, num_words);

    // Summarize the text
    summarize_text(words, num_words);

    return 0;
}