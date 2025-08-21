//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORDS][MAX_WORDS];
    int frequency[MAX_WORDS];
} word_frequency_t;

void init_word_frequency(word_frequency_t *wf) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wf->frequency[i] = 0;
    }
}

void update_word_frequency(word_frequency_t *wf, char *word) {
    int length = strlen(word);
    if (length < MIN_WORD_LENGTH) {
        return;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, wf->word[i]) == 0) {
            wf->frequency[i]++;
            return;
        }
    }
    strcpy(wf->word[0], word);
    wf->frequency[0]++;
}

void print_word_frequency(word_frequency_t *wf) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wf->frequency[i] > 0) {
            printf("%s %d\n", wf->word[i], wf->frequency[i]);
        }
    }
}

int is_spam(char *message) {
    word_frequency_t wf;
    init_word_frequency(&wf);
    char *word = strtok(message, " ");
    while (word!= NULL) {
        update_word_frequency(&wf, word);
        word = strtok(NULL, " ");
    }
    int total_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wf.frequency[i] > 0) {
            total_words += wf.frequency[i];
        }
    }
    if (total_words > 0) {
        double spam_probability = ((double)wf.frequency[0] / total_words) * 100;
        if (spam_probability > 50) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char message[1000];
    fgets(message, sizeof(message), stdin);
    if (is_spam(message)) {
        printf("Spam\n");
    } else {
        printf("Not Spam\n");
    }
    return 0;
}