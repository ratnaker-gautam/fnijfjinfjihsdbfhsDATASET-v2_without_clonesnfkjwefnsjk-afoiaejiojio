//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, char *filename) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (i < MAX_WORD_LENGTH) {
                filename[i++] = tolower(ch);
            }
        } else {
            filename[i] = '\0';
            i = 0;
        }
    }
}

int compare_words(const void *a, const void *b) {
    const WordFrequency *word1 = a;
    const WordFrequency *word2 = b;
    return strcmp(word1->word, word2->word);
}

int main() {
    char filename[MAX_WORD_LENGTH];
    read_file(stdin, filename);

    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    char word[MAX_WORD_LENGTH];
    int i = 0;
    while (i < strlen(filename)) {
        if (isalpha(filename[i])) {
            word[0] = tolower(filename[i]);
            int j = 1;
            while (isalpha(filename[i + j])) {
                word[j] = tolower(filename[i + j]);
                j++;
            }
            word[j] = '\0';

            bool found = false;
            for (int k = 0; k < num_words; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    found = true;
                    break;
                }
            }

            if (!found) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    return 1;
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
        i++;
    }

    qsort(words, num_words, sizeof(WordFrequency), compare_words);

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}