//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_PATTERNS 10
#define MAX_THREADS 10

typedef struct {
    char pattern[50];
    int index;
} pattern_t;

void *print_pattern(void *arg) {
    pattern_t *pattern = (pattern_t *) arg;
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < strlen(pattern->pattern); j++) {
            printf("%c", pattern->pattern[j]);
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    int i, j;
    pattern_t patterns[MAX_PATTERNS];
    pthread_t threads[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_PATTERNS; i++) {
        patterns[i].index = i;
        sprintf(patterns[i].pattern, "Pattern %d: ", i + 1);
        for (j = 0; j < 10; j++) {
            patterns[i].pattern[j * 5] = '*';
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, print_pattern, &patterns[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}