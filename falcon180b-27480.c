//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void loadWords(char *filename, Word *words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    int numWords = 0;
    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (strlen(word) >= MIN_WORD_LENGTH && strlen(word) <= MAX_WORD_LENGTH) {
                for (int i = 0; i < strlen(word); i++) {
                    word[i] = tolower(word[i]);
                }
                int found = 0;
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);
}

void saveWords(char *filename, Word *words, int numWords) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < numWords; i++) {
        fprintf(file, "%s %d\n", words[i].word, words[i].count);
    }

    fclose(file);
}

int isSpam(char *message, Word *words, int numWords) {
    int spamCount = 0;
    char *token = strtok(message, " \t\n\r\f\v");
    while (token!= NULL) {
        for (int i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].word) == 0) {
                spamCount += words[i].count;
                break;
            }
        }
        token = strtok(NULL, " \t\n\r\f\v");
    }

    return spamCount;
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    // Load spam words
    loadWords("spam_words.txt", words);
    numWords = sizeof(words) / sizeof(Word);

    // Load message
    char message[1000];
    printf("Enter message to check: ");
    fgets(message, sizeof(message), stdin);

    // Check if message is spam
    int spamCount = isSpam(message, words, numWords);

    // Save updated spam words
    saveWords("spam_words.txt", words, numWords);

    if (spamCount > 0) {
        printf("Message is spam with a score of %d\n", spamCount);
    } else {
        printf("Message is not spam\n");
    }

    return 0;
}