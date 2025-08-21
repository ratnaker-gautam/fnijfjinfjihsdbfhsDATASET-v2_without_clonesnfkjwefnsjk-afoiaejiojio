//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void *count_words(void *arg) {
    char *line = (char *) arg;
    char *word = strtok(line, " \t\n\r\f\v.,!?;:");
    WordCount words[MAX_WORDS];
    int num_words = 0;

    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                break;
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
        word = strtok(NULL, " \t\n\r\f\v.,!?;:");
    }

    pthread_exit(0);
}

int main() {
    FILE *file;
    char line[4096];
    pthread_t threads[10];
    int i, rc;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for (i = 0; i < 10; i++) {
        rc = pthread_create(&threads[i], NULL, count_words, (void *) line);
        if (rc) {
            printf("Error creating thread %d.\n", i);
            exit(1);
        }
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < 10; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    for (i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(file);

    return 0;
}