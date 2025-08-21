//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int isWordCharacter(char c) {
    return isalnum(c) || c == '\''; // Include apostrophes for contractions.
}

void processWord(WordCount *words, int *wordCount, const char *word) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // New unique word found
    strcpy(words[*wordCount].word, word);
    words[*wordCount].count = 1;
    (*wordCount)++;
}

void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    WordCount words[MAX_WORDS];
    int wordCount = 0;
    char buffer[MAX_WORD_LENGTH];
    char fileContent[1024 * 1024]; // Allows up to 1 MB of input
    size_t bytesRead;

    bytesRead = fread(fileContent, sizeof(char), sizeof(fileContent), file);
    fileContent[bytesRead] = '\0'; // Null-terminate the string

    fclose(file);

    char *ptr = fileContent;
    while (*ptr) {
        while (*ptr && !isWordCharacter(*ptr)) {
            ptr++;
        }

        int wordIndex = 0;
        while (*ptr && isWordCharacter(*ptr) && wordIndex < MAX_WORD_LENGTH - 1) {
            buffer[wordIndex++] = *ptr++;
        }
        buffer[wordIndex] = '\0'; // Null-terminate the word

        if (wordIndex > 0) {
            toLowerCase(buffer);
            processWord(words, &wordCount, buffer);
        }
    }

    // Display word counts
    printf("Word count for file: %s\n", filename);
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    countWordsInFile(argv[1]);
    return EXIT_SUCCESS;
}