//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define NUM_BUCKETS 26

typedef struct Word {
    char word[MAX_WORD_LEN];
    int is_misspelled;
} Word;

typedef struct Bucket {
    Word words[MAX_WORD_LEN / 2];
    struct Bucket *next;
} Bucket;

Bucket *buckets[NUM_BUCKETS];

void add_word_to_bucket(char *word) {
    int hash = tolower(*word) - 'a';
    Bucket *bucket = buckets[hash];

    while (bucket != NULL) {
        int i = 0;
        while (strcmp(bucket->words[i].word, word) != 0 && i < MAX_WORD_LEN / 2) {
            i++;
        }

        if (strcmp(bucket->words[i].word, word) == 0) {
            bucket->words[i].is_misspelled = 1;
            return;
        }

        if (i == MAX_WORD_LEN / 2) {
            Word new_word = {word, 0};
            if (bucket->next == NULL) {
                bucket->next = malloc(sizeof(Bucket));
                bucket->next->words[0] = new_word;
                bucket->next->next = NULL;
            } else {
                Bucket *new_bucket = malloc(sizeof(Bucket));
                new_bucket->words[0] = new_word;
                new_bucket->next = bucket->next;
                bucket->next = new_bucket;
            }
        }

        bucket = bucket->next;
    }
}

void check_word(char *word) {
    int hash = tolower(*word) - 'a';
    Bucket *bucket = buckets[hash];

    while (bucket != NULL) {
        int i = 0;
        while (strcmp(bucket->words[i].word, word) != 0 && i < MAX_WORD_LEN / 2) {
            i++;
        }

        if (strcmp(bucket->words[i].word, word) == 0) {
            printf("%s is spelled correctly.\n", word);
            return;
        }

        bucket = bucket->next;
    }

    printf("%s is misspelled.\n", word);
}

int main() {
    int i;
    char *words[10] = {"apple", "appel", "banana", "banan", "cherry", "cherryy", "orange", "orangee", "grape", "grapees"};

    for (i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = NULL;
    }

    for (i = 0; i < 10; i++) {
        add_word_to_bucket(words[i]);
    }

    char user_input[MAX_WORD_LEN];

    while (1) {
        printf("Enter a word to check: ");
        scanf("%s", user_input);
        check_word(user_input);
    }

    return 0;
}