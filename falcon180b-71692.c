//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void init_word(Word *w) {
    w->count = 0;
    memset(w->word, 0, MAX_WORD_LEN);
}

int is_valid_word(char *str) {
    int len = strlen(str);
    if (len < MIN_WORD_LEN || len > MAX_WORD_LEN) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isalnum(str[i])) {
            return 0;
        }
    }
    return 1;
}

int compare_words(const void *a, const void *b) {
    const Word *w1 = a;
    const Word *w2 = b;
    return strcmp(w1->word, w2->word);
}

void add_word(Word *words, int num_words, char *str) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, str) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        return;
    }
    init_word(&words[num_words]);
    strcpy(words[num_words].word, str);
    words[num_words].count = 1;
    num_words++;
}

int is_spam(char *msg) {
    int num_words = 0;
    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));
    char *token = strtok(msg, ",.?!;:");
    while (token!= NULL) {
        if (is_valid_word(token)) {
            add_word(words, num_words, token);
        }
        num_words++;
        token = strtok(NULL, ",.?!;:");
    }
    qsort(words, num_words, sizeof(Word), compare_words);
    int total_count = 0;
    for (int i = 0; i < num_words; i++) {
        total_count += words[i].count;
    }
    return total_count > 10;
}

int main() {
    char msg[1000];
    printf("Enter message: ");
    fgets(msg, sizeof(msg), stdin);
    if (is_spam(msg)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
    return 0;
}