//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_WORDS 100000
#define THREADS 4

typedef struct {
    char word[50];
    int count;
} WordCount;

void *countWords(void *arg) {
    FILE *fp = (FILE *) arg;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    char line[100];
    char word[50];
    int i;

    while (fgets(line, 100, fp)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], 50);
                word[strcspn(word, ",.?!;:\"'")] = '\0';
                if (strlen(word) > 0) {
                    for (int j = 0; j < numWords; j++) {
                        if (strcmp(words[j].word, word) == 0) {
                            words[j].count++;
                            break;
                        }
                    }
                    if (numWords < MAX_WORDS) {
                        strcpy(words[numWords].word, word);
                        words[numWords].count = 1;
                        numWords++;
                    }
                }
            }
        }
    }

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return NULL;
}

int main(int argc, char **argv) {
    FILE *fp;
    pthread_t threads[THREADS];
    int i;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    for (i = 0; i < THREADS; i++) {
        pthread_create(&threads[i], NULL, countWords, fp);
    }

    for (i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(fp);

    return 0;
}