//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowercase(char *word) {
    for(int i = 0; word[i]; i++){
        word[i] = tolower(word[i]);
    }
}

int compare(const void *a, const void *b) {
    return strcmp(((WordCount *)a)->word, ((WordCount *)b)->word);
}

void processText(FILE *file, WordCount *words, int *wordCount) {
    char ch;
    char currentWord[MAX_WORD_LENGTH];
    int index = 0;

    while ((ch = fgetc(file)) != EOF) {
        if (isalpha(ch) || ch == '\'') {
            currentWord[index++] = ch;
        } else {
            if (index > 0) {
                currentWord[index] = '\0';
                toLowercase(currentWord);

                int found = 0;
                for (int i = 0; i < *wordCount; i++) {
                    if (strcmp(words[i].word, currentWord) == 0) {
                        words[i].count++;
                        found = 1;
                        break;
                    }
                }

                if (!found && *wordCount < MAX_WORDS) {
                    strcpy(words[*wordCount].word, currentWord);
                    words[*wordCount].count = 1;
                    (*wordCount)++;
                }
                index = 0;
            }
        }
    }
    if (index > 0) {
        currentWord[index] = '\0';
        toLowercase(currentWord);
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(words[i].word, currentWord) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && *wordCount < MAX_WORDS) {
            strcpy(words[*wordCount].word, currentWord);
            words[*wordCount].count = 1;
            (*wordCount)++;
        }
    }
}

void displayResults(WordCount *words, int wordCount) {
    // Sort the words alphabetically
    qsort(words, wordCount, sizeof(WordCount), compare);
    printf("---- Word Count from the Medieval Tale ----\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    printf("-------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    WordCount words[MAX_WORDS];
    int wordCount = 0;

    processText(file, words, &wordCount);
    fclose(file);

    displayResults(words, wordCount);
    return 0;
}