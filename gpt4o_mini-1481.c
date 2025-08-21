//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void processFile(const char *filename);
void toLowerCase(char *str);
int isWordChar(char ch);

int main() {
    const char *filename = "input.txt"; // Specify the input file name
    processFile(filename);
    return 0;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[256];
    WordFrequency wordFreq[MAX_WORDS];
    int totalWords = 0, totalLines = 0, totalCharacters = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        totalLines++;
        totalCharacters += strlen(line);
        
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            toLowerCase(token);
            if (isWordChar(token[0])) {
                int found = 0;
                for (int i = 0; i < totalWords; i++) {
                    if (strcmp(wordFreq[i].word, token) == 0) {
                        wordFreq[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found && totalWords < MAX_WORDS) {
                    strcpy(wordFreq[totalWords].word, token);
                    wordFreq[totalWords].count = 1;
                    totalWords++;
                }
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    // Output results
    printf("Total lines: %d\n", totalLines);
    printf("Total words: %d\n", totalWords);
    printf("Total characters: %d\n", totalCharacters);
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordChar(char ch) {
    return isalnum(ch) || ch == '\''; // Allow alphanumeric chars and apostrophes
}