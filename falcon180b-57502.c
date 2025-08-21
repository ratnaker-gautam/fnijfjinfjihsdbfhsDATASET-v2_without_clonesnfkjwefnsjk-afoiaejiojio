//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

struct word_count *create_word_counts() {
    struct word_count *word_counts = (struct word_count *) malloc(sizeof(struct word_count) * MAX_WORDS);
    memset(word_counts, 0, sizeof(struct word_count) * MAX_WORDS);
    return word_counts;
}

void add_word(struct word_count *word_counts, char *word) {
    int len = strlen(word);
    if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
        word_counts[hash(word) % MAX_WORDS].count++;
    }
}

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ tolower(*word++);
    }
    return hash;
}

int is_spam(struct word_count *word_counts, char *text) {
    int spam_score = 0;
    int word_count = 0;
    char *word = strtok(text, " ");
    while (word!= NULL) {
        add_word(word_counts, word);
        word_count++;
        word = strtok(NULL, " ");
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            spam_score += word_counts[i].count;
        }
    }
    return spam_score > 5;
}

int main() {
    srand(time(NULL));
    struct word_count *word_counts = create_word_counts();
    char *text = "Viagra is a medication used to treat erectile dysfunction and pulmonary arterial hypertension. It was developed and is being marketed by the pharmaceutical company Pfizer. Its effectiveness for treating sexual dysfunction in women has not been demonstrated.";
    if (is_spam(word_counts, text)) {
        printf("Spam detected\n");
    } else {
        printf("Not spam\n");
    }
    return 0;
}