//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Struct for storing words
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to compare two words for qsort
int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

// Function to clean and prepare strings
void cleanString(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
        if (!isalpha(str[i]) && str[i] != ' ') {
            str[i] = ' ';
        }
    }
}

// Function to check if word already exists in the list
int findWord(WordCount *words, int wordCount, char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to count words in a file
int countWordsInFile(const char *filename, WordCount *words) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }
    
    char buffer[1024];
    int totalWords = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        cleanString(buffer);
        char *token = strtok(buffer, " ");
        
        while (token != NULL) {
            int index = findWord(words, totalWords, token);
            if (index == -1) {
                // New word found, add it to the list
                strcpy(words[totalWords].word, token);
                words[totalWords].count = 1;
                totalWords++;
            } else {
                // Increment count for found word
                words[index].count++;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);
    return totalWords;
}

// Function to print word counts
void printWordCounts(WordCount *words, int totalWords) {
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount words[MAX_WORDS] = {0};
    int totalWords = countWordsInFile(argv[1], words);
    if (totalWords == -1) {
        return EXIT_FAILURE;
    }

    // Sort words alphabetically
    qsort(words, totalWords, sizeof(WordCount), compareWords);

    // Print the sorted word counts
    printWordCounts(words, totalWords);
    
    return EXIT_SUCCESS;
}