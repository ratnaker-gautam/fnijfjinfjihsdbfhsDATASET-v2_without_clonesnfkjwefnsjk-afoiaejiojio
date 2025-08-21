//Falcon-180B DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 1000000

typedef struct {
    char *word;
    int count;
} WordCount;

void *count_words(void *arg) {
    char *line = (char *) arg;
    char *word;
    WordCount *word_counts = (WordCount *) malloc(MAX_SIZE * sizeof(WordCount));
    int num_words = 0;

    for (int i = 0; i < MAX_SIZE; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }

    while ((word = strtok(line, " \t\n\r\f"))!= NULL) {
        if (strlen(word) > 0) {
            int index = tolower(word[0]) - 'a';
            if (index >= 0 && index < 26) {
                word_counts[index].count++;
            } else {
                word_counts[26].count++;
            }
        }
        num_words++;
    }

    for (int i = 0; i < 26; i++) {
        if (word_counts[i].word!= NULL) {
            printf("Words starting with %c: %d\n", i + 'a', word_counts[i].count);
        }
    }

    if (num_words > 0) {
        printf("Total words: %d\n", num_words);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);
}

int main() {
    FILE *fp;
    char line[MAX_SIZE];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    pthread_t thread_id;
    int rc;

    while (fgets(line, MAX_SIZE, fp)!= NULL) {
        rc = pthread_create(&thread_id, NULL, count_words, line);
        if (rc) {
            printf("Error creating thread\n");
            return 1;
        }
    }

    fclose(fp);

    return 0;
}