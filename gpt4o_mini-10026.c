//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function to process a file and analyze text
void analyzeTextFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char buffer[MAX_BUFFER];
    WordFrequency wordFreq[MAX_WORDS] = {0};
    int totalWords = 0, totalSentences = 0;

    // Read each line from the file
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token != NULL) {
            // Count words and normalize to lowercase
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }

            // Count sentences based on '.', '!', '?'
            if (strchr(token, '.') || strchr(token, '!') || strchr(token, '?')) {
                totalSentences++;
            }

            // Check if the word is already in the frequency array
            int found = 0;
            for (int i = 0; i < totalWords; i++) {
                if (strcmp(wordFreq[i].word, token) == 0) {
                    wordFreq[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is new, add it to the frequency array
            if (!found && totalWords < MAX_WORDS) {
                strcpy(wordFreq[totalWords].word, token);
                wordFreq[totalWords].count = 1;
                totalWords++;
            }

            token = strtok(NULL, " \n");
        }
    }

    fclose(file);

    // Output the results
    printf("---- Text Analysis ----\n");
    printf("Total Words: %d\n", totalWords);
    printf("Total Sentences: %d\n", totalSentences);
    printf("\nWord Frequencies:\n");
    
    // Display word frequencies
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeTextFile(argv[1]);

    return EXIT_SUCCESS;
}