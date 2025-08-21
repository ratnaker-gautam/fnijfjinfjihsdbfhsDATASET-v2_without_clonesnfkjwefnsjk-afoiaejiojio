//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_WORDS 1000
#define WINDOW_SIZE 3

typedef struct {
    char word[20];
    int freq;
} Word;

void summarize(char *text, int length) {
    int i, j, window_start, window_end, max_index;
    Word words[MAX_WORDS];

    for (i = 0; i < length; i++) {
        char *token = strtok((i == 0) ? text : NULL, " .,?!:;()");
        int token_length = strlen(token);

        for (j = 0; j < MAX_WORDS && strcmp(words[j].word, token); j++);

        if (j == MAX_WORDS) {
            if (j < MAX_WORDS - 1) {
                memmove(&words[j + 1], &words[j], (MAX_WORDS - j - 1) * sizeof(Word));
            }

            strcpy(words[j].word, token);
            words[j].freq = 1;
        } else {
            words[j].freq++;
        }
    }

    for (i = 0, window_start = 0; i < length - WINDOW_SIZE + 1; i++) {
        window_end = i + WINDOW_SIZE;

        int max_freq = 0;
        for (j = 0; j < MAX_WORDS; j++) {
            if (words[j].freq > max_freq && i <= window_end - words[j].freq) {
                max_index = j;
                max_freq = words[j].freq;
            }
        }

        printf("%s (%d)\n", words[max_index].word, words[max_index].freq);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The dog barks and the fox runs away.";
    int length = strlen(text);

    summarize(text, length);

    return 0;
}