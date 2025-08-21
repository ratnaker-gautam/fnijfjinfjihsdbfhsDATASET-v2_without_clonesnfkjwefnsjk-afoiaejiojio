//Falcon-180B DATASET v1.0 Category: Text processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void *count_words(void *arg) {
    FILE *fp = (FILE *) arg;
    char line[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int i = 0;

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                break;
            }
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            token = strtok(NULL, " ");
        }
    }

    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    pthread_t thread_id;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    pthread_create(&thread_id, NULL, count_words, fp);
    pthread_join(thread_id, NULL);

    fclose(fp);
    return 0;
}