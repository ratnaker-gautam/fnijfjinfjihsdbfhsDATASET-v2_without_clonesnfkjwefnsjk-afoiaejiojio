//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t' || c == ',' || c == '.' || c == '!' || c == '?' || c == ';' || c == ':');
}

int addWord(WordFrequency *words, int uniqueWords, char *word) {
    for (int i = 0; i < uniqueWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return uniqueWords; // Word already exists
        }
    }
    
    // New word found
    strcpy(words[uniqueWords].word, word);
    words[uniqueWords].frequency = 1;
    return uniqueWords + 1; // Increment count of unique words
}

void printWordFrequencies(WordFrequency *words, int uniqueWords) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    char buffer[1024];
    WordFrequency words[MAX_WORDS];
    int uniqueWords = 0;
    int lineCount = 0, charCount = 0, wordCount = 0;
    
    while (fgets(buffer, sizeof(buffer), file)) {
        lineCount++;

        char *token = strtok(buffer, " ");
        while (token != NULL) {
            if (token[0] != '\n') { // Ignore empty tokens
                // Convert to lowercase and remove delimiters
                toLowerCase(token);
                
                char cleanWord[MAX_WORD_LENGTH] = {0};
                int j = 0;
                for (int i = 0; token[i] != '\0'; i++) {
                    if (!isDelimiter(token[i])) {
                        cleanWord[j++] = token[i];
                    }
                }
                cleanWord[j] = '\0'; // Null-terminate the cleaned word

                if (strlen(cleanWord) > 0) {
                    uniqueWords = addWord(words, uniqueWords, cleanWord);
                    wordCount++;
                }
            }
            token = strtok(NULL, " ");
        }
        charCount += strlen(buffer); // Count characters including newlines
    }

    fclose(file);
    
    printf("Total Lines: %d\n", lineCount);
    printf("Total Words: %d\n", wordCount);
    printf("Total Characters: %d\n", charCount);
    
    printWordFrequencies(words, uniqueWords);

    return 0;
}