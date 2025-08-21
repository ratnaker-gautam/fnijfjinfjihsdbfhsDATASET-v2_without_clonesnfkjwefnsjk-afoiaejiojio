//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

char *filename;
FILE *fp;
char ch;
int word_count = 0;
WordFrequency words[MAX_WORDS];
pthread_t threads[MAX_THREADS];

void *count_words(void *arg) {
    int i, j;
    char *word;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count == 0) {
            word = &words[i].word[0];
            for (j = 0; j < MAX_WORD_LENGTH; j++) {
                if ((ch = fgetc(fp)) == EOF || isspace(ch)) {
                    if (j > 0) {
                        word[j] = '\0';
                        strcpy(words[i].word, word);
                        words[i].count++;
                    }
                    break;
                }
                else {
                    word[j] = tolower(ch);
                }
            }
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int i, c;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    filename = argv[1];
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, count_words, NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(fp);
    return 0;
}