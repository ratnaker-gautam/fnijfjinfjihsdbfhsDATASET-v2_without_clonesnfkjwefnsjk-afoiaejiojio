//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define NUM_BUCKETS 256

typedef struct word {
    char str[MAX_WORD_LENGTH];
    int count;
} word_t;

word_t *words;
int bucket_index[NUM_BUCKETS];

void insert_word(char *word) {
    int hash = 0;
    int index;

    for (int i = 0; i < strlen(word); i++) {
        hash += word[i];
    }

    index = hash % NUM_BUCKETS;

    if (bucket_index[index] == -1) {
        words = realloc(words, sizeof(word_t) * (words ? ((size_t) (sizeof(word_t) * (words->count + 1))) : 1));
        strcpy(words[words->count].str, word);
        words[words->count].count = 1;
        bucket_index[index] = words->count;
        words->count++;
    } else {
        words = realloc(words, sizeof(word_t) * (words ? ((size_t) (sizeof(word_t) * (words->count + 1))) : 1));
        strcpy(words[bucket_index[index]].str, word);
        words[bucket_index[index]].count++;
    }
}

int main() {
    char input[1024];
    char *token;

    words = calloc(1, sizeof(word_t));
    for (int i = 0; i < NUM_BUCKETS; i++) {
        bucket_index[i] = -1;
    }

    while (fgets(input, sizeof(input), stdin) != NULL) {
        token = strtok(input, " ,.!?:;\"'()[]{}<>|/\\t\n");

        while (token != NULL) {
            int len = strlen(token);
            if (len > 0 && len < MAX_WORD_LENGTH) {
                insert_word(token);
            }
            token = strtok(NULL, " ,.!?:;\"'()[]{}<>|/\\t\n");
        }
    }

    for (int i = 0; i < words->count; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    free(words);
    return 0;
}