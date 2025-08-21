//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[1000];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words (%d) reached\n", MAX_WORDS);
                break;
            }

            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                printf("Word length exceeds limit (%d)\n", MAX_WORD_LENGTH);
                break;
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;

            num_words++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}