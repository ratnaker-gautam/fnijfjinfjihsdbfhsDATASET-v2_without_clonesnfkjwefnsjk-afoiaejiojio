//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    const Word *word1 = a;
    const Word *word2 = b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char *word;
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.!?;:\"'()[]{}<>");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words, exiting...\n");
                exit(1);
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
            word = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(Word), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}