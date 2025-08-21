//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isWordCharacter(char ch) {
    return isalpha(ch) || ch == '\''; // Handle apostrophes in words
}

void addWord(WordFrequency* wordFreqs, int* numWords, const char* word) {
    for (int i = 0; i < *numWords; i++) {
        if (strcmp(wordFreqs[i].word, word) == 0) {
            wordFreqs[i].count++;
            return;
        }
    }

    if (*numWords < MAX_WORDS) {
        strcpy(wordFreqs[*numWords].word, word);
        wordFreqs[*numWords].count = 1;
        (*numWords)++;
    }
}

void analyzeFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    WordFrequency wordFreqs[MAX_WORDS];
    int numWords = 0;
    int lines = 0, words = 0, characters = 0;
    char buffer[MAX_WORD_LENGTH];
    char ch;
    int inWord = 0;

    while ((ch = fgetc(file)) != EOF) {
        characters++;
        if (ch == '\n') {
            lines++;
            if (inWord) {
                inWord = 0; // If we were in a word, close it
            }
        }

        if (isWordCharacter(ch)) {
            if (!inWord) {
                inWord = 1; // Start of a new word
                buffer[0] = ch;
                int length = 1;

                while ((ch = fgetc(file)) != EOF && isWordCharacter(ch)) {
                    buffer[length++] = ch;
                }
                buffer[length] = '\0';
                addWord(wordFreqs, &numWords, buffer);
                words++;
                ungetc(ch, file); // Put the character back if EOF was not reached
            }
        } else {
            inWord = 0; // Not in a word anymore
        }
    }

    fclose(file);

    // Print results
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
    printf("\nWord Frequencies:\n");

    // Sort word frequencies for output
    for (int i = 0; i < numWords; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (wordFreqs[i].count < wordFreqs[j].count) {
                WordFrequency temp = wordFreqs[i];
                wordFreqs[i] = wordFreqs[j];
                wordFreqs[j] = temp;
            }
        }
    }

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].count);
    }
}


int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeFile(argv[1]);

    return EXIT_SUCCESS;
}