//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;
    return strcmp(word1->word, word2->word);
}

void count_words(char *text, struct word_count *words, int num_words) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words == MAX_WORDS) {
                printf("Error: too many unique words in text.\n");
                exit(1);
            }
            strncpy(words[num_words].word, word, MAX_WORD_LENGTH);
            words[num_words].count = 1;
            num_words++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(struct word_count *words, int num_words) {
    qsort(words, num_words, sizeof(struct word_count), compare_words);
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }
    char text[1000000];
    fread(text, 1, sizeof(text), file);
    fclose(file);
    int num_words = 0;
    struct word_count words[MAX_WORDS];
    count_words(text, words, num_words);
    print_word_counts(words, num_words);
    return 0;
}