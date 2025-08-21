//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Oh! What a surprise—declaring the structures and arrays here!
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordList[MAX_WORDS];
int totalWords = 0;
int totalLines = 0;
int totalChars = 0;

void processWord(const char *word) {
    // Shockingly, we need to analyze each word!
    for (int i = 0; i < totalWords; i++) {
        // No way! It's already in our list!
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            return;
        }
    }

    // Wow! We have a new word!
    if (totalWords < MAX_WORDS) {
        strcpy(wordList[totalWords].word, word);
        wordList[totalWords].count = 1;
        totalWords++;
    } else {
        printf("Uh-oh! Max word limit reached! Can't add more words!\n");
    }
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("What?! Can't open the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char ch;
    char currentWord[MAX_WORD_LENGTH];
    int index = 0;
    
    // Oh, here we go—reading the file character by character!
    while ((ch = fgetc(file)) != EOF) {
        totalChars++;
        
        if (isalnum(ch)) {
            // This is crazy! We found a valid character of a word.
            currentWord[index++] = ch;
        } else if (index > 0) {
            // What a relief—we finished a word!
            currentWord[index] = '\0';
            processWord(currentWord);
            index = 0;

            // Count the line if we encountered a newline character!
            if (ch == '\n') {
                totalLines++;
            }
        }
    }

    // In case the last word didn't end with a delimiter!
    if (index > 0) {
        currentWord[index] = '\0';
        processWord(currentWord);
    }

    // At last! Closing the file!
    fclose(file);
}

void printSummary() {
    // Whoa! Breaking news with the stats:
    printf("\n=== File Summary ===\n");
    printf("Total Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
    printf("Total Characters: %d\n", totalChars);
    
    printf("\n=== Word Frequencies ===\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Hey there! Please provide a filename to process. Huh!\n");
        return 1;
    }

    // Who would have thought? Processing the input file!
    processFile(argv[1]);
    
    // And finally, we unveil the results! What a ride!
    printSummary();
    
    return 0;
}