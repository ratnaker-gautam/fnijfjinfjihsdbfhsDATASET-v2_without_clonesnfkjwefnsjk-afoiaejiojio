//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STR_LENGTH 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_STR_LENGTH];
    char *token;
    int line_count = 0;
    int word_count = 0;
    WordCount words[MAX_WORDS];

    // Initialize all words to have a count of 0
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Open the log file
    file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Read each line of the log file
    while (fgets(line, MAX_STR_LENGTH, file)!= NULL) {
        line_count++;

        // Tokenize the line into words
        token = strtok(line, " ");
        while (token!= NULL) {
            word_count++;

            // Check if we've reached the maximum number of words
            if (word_count >= MAX_WORDS) {
                printf("Error: Too many words in log file.\n");
                fclose(file);
                return 1;
            }

            // Convert the word to lowercase and add it to the word count
            char *lowercase_word = strdup(token);
            for (int i = 0; i < strlen(lowercase_word); i++) {
                lowercase_word[i] = tolower(lowercase_word[i]);
            }
            int word_index = hash(lowercase_word);
            if (words[word_index].word == NULL) {
                words[word_index].word = strdup(lowercase_word);
            }
            words[word_index].count++;

            token = strtok(NULL, " ");
        }
    }

    // Close the log file
    fclose(file);

    // Print the word counts
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word!= NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}

// Helper function to hash a string to an integer index
int hash(char *str) {
    int hash = 0;
    for (int i = 0; i < strlen(str); i++) {
        hash += tolower(str[i]);
    }
    return hash % MAX_WORDS;
}