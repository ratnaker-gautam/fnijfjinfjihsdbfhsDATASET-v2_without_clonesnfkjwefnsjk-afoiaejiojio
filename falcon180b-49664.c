//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void add_word(Word words[], int num_words, char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        len = MAX_WORD_LENGTH;
    }
    strncpy(words[num_words].word, word, len);
    words[num_words].word[len] = '\0';
    words[num_words].count = 0;
    num_words++;
}

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcmp(word1->word, word2->word);
}

void count_words(Word words[], int num_words, char *sentence) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            add_word(words, num_words, word);
        }
        word = strtok(NULL, " ");
    }
}

void print_words(Word words[], int num_words) {
    qsort(words, num_words, sizeof(Word), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char sentence[1000];
    Word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(sentence, sizeof(sentence), file)!= NULL) {
        count_words(words, num_words, sentence);
    }

    fclose(file);
    print_words(words, num_words);

    return 0;
}