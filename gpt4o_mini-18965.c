//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: enthusiastic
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

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int findWord(WordFrequency *words, int totalWords, char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void processTextFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Oops! Could not open file: %s\n", filename);
        return;
    }

    char line[512];
    WordFrequency words[MAX_WORDS];
    int totalWords = 0, totalLines = 0, totalCharacters = 0;

    while (fgets(line, sizeof(line), file)) {
        totalLines++;
        totalCharacters += strlen(line);

        char *token = strtok(line, " \t\n");
        while (token) {
            toLowerCase(token);
            int index = findWord(words, totalWords, token);
            if (index == -1) {
                if (totalWords < MAX_WORDS) {
                    strcpy(words[totalWords].word, token);
                    words[totalWords].count = 1;
                    totalWords++;
                }
            } else {
                words[index].count++;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    // Display Results
    printf("\n🎉 Text Processing Results 🎉\n");
    printf("=================================\n");
    printf("Total Lines: %d\n", totalLines);
    printf("Total Characters: %d\n", totalCharacters);
    printf("Total Unique Words: %d\n", totalWords);
    printf("\nWord Frequencies:\n");

    for (int i = 0; i < totalWords; i++) {
        printf("'%s': %d times\n", words[i].word, words[i].count);
    }

    printf("\nHope you enjoyed this text analysis! Keep coding! 🎈\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processTextFile(argv[1]);
    return 0;
}