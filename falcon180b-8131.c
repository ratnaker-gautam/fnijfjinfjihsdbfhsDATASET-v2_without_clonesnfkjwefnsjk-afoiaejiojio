//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void loadWords(const char *filename, WordCount words[]) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading word list\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
                word[len - 1] = '\0'; // remove trailing punctuation
                for (int i = 0; i < len; i++) {
                    word[i] = tolower(word[i]);
                }
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (words[i].count == 0) {
                        strcpy(words[i].word, word);
                        words[i].count = 1;
                        break;
                    } else if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);
}

int isSpam(const char *message, WordCount words[]) {
    int numSpamWords = 0;
    int totalWords = 0;

    char *token = strtok(message, " ");
    while (token!= NULL) {
        int len = strlen(token);
        if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
            token[len - 1] = '\0'; // remove trailing punctuation
            for (int i = 0; i < len; i++) {
                token[i] = tolower(token[i]);
            }
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    numSpamWords++;
                    break;
                }
            }
        }
        totalWords++;
        token = strtok(NULL, " ");
    }

    if (numSpamWords > 0 && (float)numSpamWords / totalWords >= 0.1) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <word_list> <message>\n", argv[0]);
        return 1;
    }

    WordCount words[MAX_WORDS];
    loadWords(argv[1], words);

    char *message = argv[2];
    int isSpamResult = isSpam(message, words);

    if (isSpamResult) {
        printf("Message is spam\n");
    } else {
        printf("Message is not spam\n");
    }

    return 0;
}