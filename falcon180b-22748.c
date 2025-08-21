//Falcon-180B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

struct word_count {
    char word[WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void process_word(char *word) {
    int length = strlen(word);
    if (length < 3) {
        return;
    }
    if (isalpha(word[0]) && isalpha(word[length - 1])) {
        for (int i = 0; i < length - 2; i++) {
            if (!isalpha(word[i])) {
                return;
            }
        }
        printf("%s\n", word);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in input file.\n");
                return 1;
            }
            strcpy(words[num_words].word, token);
            num_words++;
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        process_word(words[i].word);
    }

    fclose(file);
    return 0;
}