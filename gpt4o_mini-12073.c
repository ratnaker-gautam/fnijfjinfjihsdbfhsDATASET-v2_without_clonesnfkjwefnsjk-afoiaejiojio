//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

// Function to compare two WordFreq structures (for sorting)
int compare(const void *a, const void *b) {
    return ((WordFreq *)b)->frequency - ((WordFreq *)a)->frequency; // Sort in descending order
}

// Function to clean and normalize the input word
void clean_word(char *word) {
    char *p = word;
    while (*p) {
        *p = tolower((unsigned char)*p); // Convert to lowercase
        p++;
    }
    // Remove invalid characters
    p = word;
    char *end = word + strlen(word) - 1;
    while (end > p && !isalnum((unsigned char)*end)) end--;
    *(end + 1) = '\0';
    while (*p && !isalnum((unsigned char)*p)) p++;
    if (p != word) {
        memmove(word, p, strlen(p) + 1);
    }
}

int main() {
    WordFreq words[MAX_WORDS] = {0}; // Array to store words and their frequencies
    int word_count = 0;

    char buffer[1024];
    
    printf("Enter text (type 'exit' on a new line to stop):\n");
    
    // Reading lines until "exit" is entered
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }

        char *token = strtok(buffer, " \n");
        
        // Process each word in the line
        while (token) {
            clean_word(token); // Clean the word

            // Check if the word is not empty
            if (strlen(token) > 0) {
                int found = 0;
                for (int i = 0; i < word_count; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].frequency++;
                        found = 1;
                        break;
                    }
                }
                // If word is not found, add it to the list
                if (!found && word_count < MAX_WORDS) {
                    strcpy(words[word_count].word, token);
                    words[word_count].frequency = 1;
                    word_count++;
                }
            }
            token = strtok(NULL, " \n");
        }
    }

    // Sort the words by frequency
    qsort(words, word_count, sizeof(WordFreq), compare);
    
    // Print the word frequencies
    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
    
    return 0;
}