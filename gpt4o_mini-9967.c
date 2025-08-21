//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

void displayUsage() {
    printf("Usage: word_frequency_counter <filename>\n");
    printf("Counts the frequency of each word in the specified text file.\n");
}

bool isSeparator(char c) {
    return c == ' ' || c == '\n' || c == '\t' || c == '.' || c == ',' || c == ';' || c == '!' || 
           c == '?' || c == '"' || c == '\'' || c == '(' || c == ')' || c == '[' || c == ']' || 
           c == '{' || c == '}';
}

int findWord(WordEntry words[], int wordCount, const char* targetWord) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, targetWord) == 0) {
            return i;
        }
    }
    return -1;
}

void processFile(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordEntry words[MAX_WORDS];
    int wordCount = 0;
    char currentWord[MAX_WORD_LENGTH];
    int index = 0;

    while (true) {
        char ch = fgetc(file);
        if (feof(file)) break;
        
        if (isSeparator(ch)) {
            if (index > 0) {
                currentWord[index] = '\0';
                index = 0;

                int wordIndex = findWord(words, wordCount, currentWord);
                if (wordIndex == -1) {
                    if (wordCount < MAX_WORDS) {
                        strcpy(words[wordCount].word, currentWord);
                        words[wordCount].count = 1;
                        wordCount++;
                    } else {
                        printf("Word limit reached, cannot count more words.\n");
                    }
                } else {
                    words[wordIndex].count++;
                }
            }
        } else {
            if (index < MAX_WORD_LENGTH - 1) {
                currentWord[index++] = ch;
            } else {
                printf("Word length exceeds maximum allowed length.\n");
            }
        }
    }

    // Handle the last word if there is one
    if (index > 0) {
        currentWord[index] = '\0';
        int wordIndex = findWord(words, wordCount, currentWord);
        if (wordIndex == -1) {
            if (wordCount < MAX_WORDS) {
                strcpy(words[wordCount].word, currentWord);
                words[wordCount].count = 1;
                wordCount++;
            } else {
                printf("Word limit reached, cannot count more words.\n");
            }
        } else {
            words[wordIndex].count++;
        }
    }

    fclose(file);

    // Display the results
    printf("Word Frequency Count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage();
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}