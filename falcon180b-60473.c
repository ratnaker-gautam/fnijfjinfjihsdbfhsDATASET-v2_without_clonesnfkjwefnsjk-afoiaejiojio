//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50
#define MIN_WORD_LEN 3

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void loadWords(const char* filename, WordCount* words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LEN];
    WordCount wordCount = {0};

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
                strcpy(wordCount.word, word);
                wordCount.count++;
                word = strtok(NULL, ",.?!;:");
            } else {
                word = strtok(NULL, ",.?!;:");
            }
        }
    }

    fclose(file);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count == 0) {
            strcpy(words[i].word, wordCount.word);
            words[i].count = wordCount.count;
            break;
        }
    }
}

int isSpam(const char* message, WordCount* words) {
    int spamCount = 0;

    char* token = strtok(message, ",.?!;:");
    while (token!= NULL) {
        int len = strlen(token);
        if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
            bool found = false;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                spamCount++;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }

    return spamCount;
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <spam_words_file> <message_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    WordCount words[MAX_WORDS];
    loadWords(argv[1], words);

    FILE* messageFile = fopen(argv[2], "r");
    if (messageFile == NULL) {
        printf("Error: could not open file %s\n", argv[2]);
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, messageFile)!= NULL) {
        int spamCount = isSpam(line, words);
        if (spamCount > 0) {
            printf("Spam detected in message: %s\n", line);
        }
    }

    fclose(messageFile);

    return 0;
}