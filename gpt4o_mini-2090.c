//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordCount;

void toLowerCase(char *str) {
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

int isWordCharacter(char c) {
    return isalnum(c) || c == '\'';
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char buffer[1024];
    WordCount wordCounts[MAX_WORDS];
    int wordCountIndex = 0;
    int totalWords = 0, totalLines = 0, totalCharacters = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        totalLines++;
        char *token = strtok(buffer, " \n\t\r");
        while (token) {
            totalCharacters += strlen(token);
            char word[MAX_WORD_LENGTH];
            int i = 0;
            while (isWordCharacter(*token) && i < MAX_WORD_LENGTH - 1) {
                word[i++] = *token++;
            }
            word[i] = '\0';

            if (strlen(word) > 0) {
                toLowerCase(word);
                int found = 0;
                for (int j = 0; j < wordCountIndex; j++) {
                    if (strcmp(wordCounts[j].word, word) == 0) {
                        wordCounts[j].frequency++;
                        found = 1;
                        break;
                    }
                }
                if (!found && wordCountIndex < MAX_WORDS) {
                    strcpy(wordCounts[wordCountIndex].word, word);
                    wordCounts[wordCountIndex].frequency = 1;
                    wordCountIndex++;
                }
                totalWords++;
            }
            token = strtok(NULL, " \n\t\r");
        }
    }

    fclose(file);

    printf("Total Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
    printf("Total Characters: %d\n", totalCharacters);
    printf("\nWord Frequencies:\n");
    
    for (int i = 0; i < wordCountIndex; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);

    return EXIT_SUCCESS;
}