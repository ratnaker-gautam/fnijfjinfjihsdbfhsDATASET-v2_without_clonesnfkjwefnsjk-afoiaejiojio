//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

struct word {
    char *word;
    int count;
};

struct word *words = NULL;
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words\n");
        return;
    }
    struct word *new_word = malloc(sizeof(struct word));
    if (new_word == NULL) {
        printf("Error: Out of memory\n");
        return;
    }
    new_word->word = strdup(word);
    new_word->count = 1;
    words = realloc(words, sizeof(struct word) * ++num_words);
    words[num_words - 1] = *new_word;
    free(new_word);
}

void load_words(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        exit(1);
    }
    char line[1000];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) >= MIN_WORD_LENGTH && strlen(word) <= MAX_WORD_LENGTH) {
                add_word(word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
    fclose(fp);
}

void print_words() {
    printf("Words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void free_words() {
    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);
    words = NULL;
    num_words = 0;
}

void train(char *filename) {
    load_words(filename);
}

int is_spam(char *message) {
    int spam_score = 0;
    char *word = strtok(message, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                spam_score += words[i].count;
                break;
            }
        }
        if (i == num_words) {
            add_word(word);
        }
        word = strtok(NULL, ",.?!;:");
    }
    return spam_score > 0;
}

int main() {
    char *filename = "spam_training.txt";
    train(filename);
    char *message = "Buy now and get rich quick!";
    if (is_spam(message)) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }
    free_words();
    return 0;
}