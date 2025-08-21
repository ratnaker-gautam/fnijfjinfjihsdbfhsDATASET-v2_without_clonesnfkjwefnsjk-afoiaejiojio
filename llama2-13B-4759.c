//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 1000
#define M 50

int main() {
    int i, j, k;
    char str[N];
    char *words[M];
    int word_freq[M];
    int max_word_freq = 0;

    // Generate a random sentence
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[N] = '\0';

    // Tokenize the sentence
    words[0] = strtok(str, " ");
    for (i = 1; i < M; i++) {
        words[i] = strtok(NULL, " ");
    }
    words[M] = NULL;

    // Count the frequency of each word
    for (i = 0; i < M; i++) {
        word_freq[i] = 0;
    }
    for (j = 0; j < N; j++) {
        for (k = 0; k < M; k++) {
            if (strcmp(words[k], words[j]) == 0) {
                word_freq[k]++;
            }
        }
    }

    // Print the top N most frequent words
    for (i = 0; i < M; i++) {
        if (word_freq[i] > max_word_freq) {
            max_word_freq = word_freq[i];
            printf("%s %d\n", words[i], word_freq[i]);
        }
    }

    return 0;
}