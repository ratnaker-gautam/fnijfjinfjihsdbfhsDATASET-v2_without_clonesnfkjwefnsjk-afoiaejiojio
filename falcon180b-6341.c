//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_spam;
} Word;

int main() {
    FILE *fp;
    char line[1024];
    int word_count = 0;
    Word words[MAX_WORDS];

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open spam_words.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (word_count >= MAX_WORDS) {
                printf("Error: too many words in spam_words.txt\n");
                return 1;
            }
            strcpy(words[word_count].word, word);
            words[word_count].is_spam = 1;
            word_count++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    fp = fopen("email.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open email.txt\n");
        return 1;
    }

    int spam_count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    spam_count++;
                    break;
                }
            }
            if (i == word_count) {
                word_count++;
                strcpy(words[word_count - 1].word, word);
                words[word_count - 1].is_spam = 0;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    printf("Spam count: %d\n", spam_count);

    return 0;
}