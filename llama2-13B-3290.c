//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT_MAX 100000
#define WORD_SEP " "

struct word {
    char *word;
    int count;
};

int main() {
    srand(time(NULL));

    // Generate a random text
    char text[100];
    for (int i = 0; i < 100; i++) {
        text[i] = 'a' + (rand() % 26);
    }

    // Tokenize the text into words
    char *words[WORD_COUNT_MAX];
    int words_count = tokenize(text, words, WORD_COUNT_MAX);

    // Create a list of word structures
    struct word *word_list = malloc(words_count * sizeof(struct word));
    for (int i = 0; i < words_count; i++) {
        word_list[i].word = words[i];
        word_list[i].count = 1;
    }

    // Calculate the word frequencies
    for (int i = 0; i < words_count; i++) {
        for (int j = i + 1; j < words_count; j++) {
            if (strcmp(word_list[i].word, word_list[j].word) == 0) {
                word_list[i].count++;
                break;
            }
        }
    }

    // Print the word frequencies
    for (int i = 0; i < words_count; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }

    return 0;
}

// Tokenize a text into words
int tokenize(char *text, char **words, int max_words) {
    int words_count = 0;
    char *word = strtok(text, WORD_SEP);

    while (word != NULL && words_count < max_words) {
        words[words_count++] = word;
        word = strtok(NULL, WORD_SEP);
    }

    return words_count;
}