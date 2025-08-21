//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Structure to keep track of words and their counts
typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to compare two words in the context of sorting
int compare(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;
    return strcmp(wordCountA->word, wordCountB->word);
}

// Function to count the words in a line and store them to the dictionary
int countWords(char *line, WordCount *dictionary, int *totalWords) {
    char *token;
    int found = 0;
    token = strtok(line, " \n\t");
    
    while (token != NULL) {
        // Normalize the word: remove punctuation and convert to lower case
        char normalized[MAX_WORD_LENGTH] = {0};
        int j = 0;
        for (int i = 0; token[i] != '\0'; ++i) {
            if (isalpha(token[i])) {
                normalized[j++] = tolower(token[i]);
            }
        }
        normalized[j] = '\0';

        // Check if the word already exists in the dictionary
        int exists = 0;
        for (int i = 0; i < *totalWords; ++i) {
            if (strcmp(dictionary[i].word, normalized) == 0) {
                dictionary[i].count++;
                exists = 1;
                break;
            }
        }
        // If the word is not found, add it to the dictionary
        if (!exists && j > 0) {
            strcpy(dictionary[*totalWords].word, normalized);
            dictionary[*totalWords].count = 1;
            (*totalWords)++;
        }
        token = strtok(NULL, " \n\t");
    }
    return found;
}

// Function to print the word count results
void printWordCounts(WordCount *dictionary, int totalWords) {
    printf("\nWord Count Summary:\n");
    printf("---------------------\n");
    for (int i = 0; i < totalWords; ++i) {
        printf("%s: %d\n", dictionary[i].word, dictionary[i].count);
    }
    printf("---------------------\n");
}

// The main function of the program
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open the file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount dictionary[MAX_LINE_LENGTH];  // Adjust for maximum unique words
    int totalWords = 0;

    // Read lines from the file and count words
    while (fgets(line, sizeof(line), file)) {
        countWords(line, dictionary, &totalWords);
    }

    fclose(file);

    // Sort the word count array
    qsort(dictionary, totalWords, sizeof(WordCount), compare);

    // Print the results
    printWordCounts(dictionary, totalWords);

    return 0;
}