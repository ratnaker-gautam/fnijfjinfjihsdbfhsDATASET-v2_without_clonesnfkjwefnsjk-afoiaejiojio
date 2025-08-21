//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

char *read_word(FILE *file) {
    char word[MAX_WORD_LENGTH];
    char *result = NULL;
    int length = 0;
    int in_word = 0;

    while (!in_word && (fscanf(file, "%c", &word[length]) == 1)) {
        if (isalpha(word[length])) {
            in_word = 1;
        } else {
            length = 0;
        }
    }

    if (in_word) {
        while (fscanf(file, "%c", &word[length]) == 1) {
            if (!isalpha(word[length])) {
                in_word = 0;
                break;
            }
            length++;
            if (length >= MAX_WORD_LENGTH) {
                break;
            }
        }
    }

    if (in_word) {
        word[length] = '\0';
        result = strdup(word);
    }

    return result;
}

void count_words(FILE *file, WordCount *words) {
    char *word;
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    while ((word = read_word(file))!= NULL) {
        int index = 0;
        while (index < MAX_WORDS && strlen(word) > strlen(words[index].word)) {
            index++;
        }
        if (index < MAX_WORDS) {
            strcpy(words[index].word, word);
            words[index].count++;
        }
    }
}

void print_word_counts(WordCount *words) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char **argv) {
    FILE *file;
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    count_words(file, words);
    fclose(file);

    print_word_counts(words);

    return 0;
}