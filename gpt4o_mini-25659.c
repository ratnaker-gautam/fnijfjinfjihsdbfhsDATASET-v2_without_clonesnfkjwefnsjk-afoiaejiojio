//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void processFile(const char *filename, Word words[], int *wordCount);
void printWordCount(Word words[], int wordCount);
int findWordIndex(Word words[], int wordCount, const char *word);
void toLowerCase(char *str);
int isDelimiter(char ch);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    Word words[MAX_WORDS];
    int wordCount = 0;

    processFile(argv[1], words, &wordCount);
    printWordCount(words, wordCount);

    return EXIT_SUCCESS;
}

void processFile(const char *filename, Word words[], int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *ptr = buffer;
        char wordBuffer[MAX_WORD_LENGTH];
        int idx = 0;

        while (*ptr) {
            if (isDelimiter(*ptr)) {
                if (idx > 0) { // End of a word
                    wordBuffer[idx] = '\0';
                    toLowerCase(wordBuffer);
                    int index = findWordIndex(words, *wordCount, wordBuffer);

                    if (index >= 0) {
                        words[index].count++;
                    } else if (*wordCount < MAX_WORDS) { // New word
                        strcpy(words[*wordCount].word, wordBuffer);
                        words[*wordCount].count = 1;
                        (*wordCount)++;
                    }
                    idx = 0; // Reset for next word
                }
            } else {
                if (idx < MAX_WORD_LENGTH - 1) {
                    wordBuffer[idx++] = *ptr; // Add character to word buffer
                }
            }
            ptr++;
        }

        // Check for the last word in the line
        if (idx > 0) {
            wordBuffer[idx] = '\0';
            toLowerCase(wordBuffer);
            int index = findWordIndex(words, *wordCount, wordBuffer);

            if (index >= 0) {
                words[index].count++;
            } else if (*wordCount < MAX_WORDS) { // New word
                strcpy(words[*wordCount].word, wordBuffer);
                words[*wordCount].count = 1;
                (*wordCount)++;
            }
        }
    }

    fclose(file);
}

void printWordCount(Word words[], int wordCount) {
    printf("Word Count Results:\n");
    printf("--------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int findWordIndex(Word words[], int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Return index if word found
        }
    }
    return -1; // Word not found
}

void toLowerCase(char *str) {
    for (; *str; ++str) {
        *str = (*str >= 'A' && *str <= 'Z') ? *str + 32 : *str; // Convert to lower case
    }
}

int isDelimiter(char ch) {
    // Check for spaces, punctuation, and newline characters
    return ch == ' ' || ch == '\n' || ch == '\t' || 
           ch == '.' || ch == ',' || ch == ';' || 
           ch == '!' || ch == '?' || ch == '"';
}