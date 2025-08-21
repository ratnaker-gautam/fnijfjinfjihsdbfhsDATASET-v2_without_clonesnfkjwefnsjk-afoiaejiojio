//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_WORDS 100
#define MAX_LEN 50
#define SECONDS 10

void print_words(char **words) {
    int i = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i] != NULL) {
            printf("%s ", words[i]);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    char *words[MAX_WORDS];
    int i, j, len, index, score = 0;
    char str[MAX_LEN];

    for (i = 0; i < MAX_WORDS; i++) {
        words[i] = (char *) malloc(MAX_LEN * sizeof(char));
    }

    clock_t start = clock();

    for (i = 0; i < SECONDS * CLOCKS_PER_SEC / 1000; i++) {
        for (j = 0; j < 2; j++) {
            len = rand() % (MAX_LEN / 2) * 2 + 1;
            for (index = 0; index < len; index++) {
                str[index] = 'a' + (rand() % 26);
            }
            str[len] = '\0';
            words[rand() % MAX_WORDS] = strdup(str);
        }
    }

    print_words(words);

    for (i = 0; i < MAX_WORDS; i++) {
        scanf("%s", str);
        if (strcmp(str, words[i]) == 0) {
            score++;
        }
    }

    clock_t end = clock();
    double duration = (end - start) / CLOCKS_PER_SEC;
    printf("Score: %d, Duration: %.2f seconds.\n", score, duration);

    for (i = 0; i < MAX_WORDS; i++) {
        free(words[i]);
    }

    return 0;
}