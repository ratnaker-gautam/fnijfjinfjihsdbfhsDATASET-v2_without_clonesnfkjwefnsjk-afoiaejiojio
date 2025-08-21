//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define SPAM_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_spam;
} Word;

void load_words(Word words[]) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i = 0;

    fp = fopen("words.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        if (i >= MAX_WORDS) {
            printf("Error: Too many words\n");
            exit(1);
        }

        strcpy(words[i].word, line);
        words[i].is_spam = 0;
        i++;
    }

    fclose(fp);
}

int is_spam(char message[], Word words[]) {
    int i, j, k;
    int num_spam_words = 0;
    int num_words = 0;

    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            num_words++;

            for (j = 0; j < i; j++) {
                if (isalpha(message[j])) {
                    k = 0;

                    while (words[k].word[j] == message[j]) {
                        j++;
                        k++;

                        if (j >= strlen(message)) {
                            break;
                        }

                        if (k >= MAX_WORDS) {
                            break;
                        }
                    }

                    if (k == strlen(words[k].word)) {
                        num_spam_words++;
                        break;
                    }
                }
            }
        }
    }

    if (num_spam_words >= (num_words * SPAM_THRESHOLD)) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Word words[MAX_WORDS];
    char message[MAX_WORD_LENGTH];

    load_words(words);

    printf("Enter a message: ");
    fgets(message, MAX_WORD_LENGTH, stdin);

    if (is_spam(message, words)) {
        printf("This message is spam\n");
    } else {
        printf("This message is not spam\n");
    }

    return 0;
}