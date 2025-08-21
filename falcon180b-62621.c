//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_WORDS 1000

char *words[MAX_WORDS];

void *thread_func(void *arg) {
    int i;
    char *word = (char *)arg;

    for (i = 0; i < strlen(word); i++) {
        printf("%c", word[i]);
        usleep(50000); // adjust this value to change typing speed
    }

    return NULL;
}

int main() {
    int i, num_words = 0;
    char word[100];
    FILE *fp;
    char line[1000];

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Maximum number of words reached\n");
            break;
        }
        words[num_words++] = strdup(line);
    }

    fclose(fp);

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < num_words; i++) {
        strcpy(word, words[i]);
        pthread_create(&threads[i % NUM_THREADS], NULL, thread_func, word);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}