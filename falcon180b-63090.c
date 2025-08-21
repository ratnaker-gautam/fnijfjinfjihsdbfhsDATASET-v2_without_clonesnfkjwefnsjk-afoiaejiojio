//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *) a;
    Word *wordB = (Word *) b;
    return wordB->count - wordA->count;
}

int isSpam(char *email) {
    FILE *fp;
    char line[1024];
    char *word;
    int i = 0;
    Word words[MAX_WORDS];

    fp = fopen("spam_words.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open spam_words.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (strlen(word) >= MIN_WORD_LENGTH && strlen(word) <= MAX_WORD_LENGTH) {
                for (int j = 0; j < i; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (i >= MAX_WORDS) {
                    printf("Warning: maximum number of words reached\n");
                    break;
                }
                strcpy(words[i].word, word);
                words[i].count = 1;
                i++;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    qsort(words, i, sizeof(Word), compareWords);

    for (int j = 0; j < i; j++) {
        if (words[j].count >= 3) {
            printf("%s: %d\n", words[j].word, words[j].count);
        }
    }

    if (i == 0) {
        printf("No spam words found in email\n");
    } else {
        printf("Email contains %d or more occurrences of spam words\n", 3);
        return 1;
    }

    return 0;
}

int main() {
    char email[1024];
    printf("Enter email: ");
    fgets(email, sizeof(email), stdin);
    isSpam(email);
    return 0;
}