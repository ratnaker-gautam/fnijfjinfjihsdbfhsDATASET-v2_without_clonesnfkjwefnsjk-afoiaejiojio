//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

bool is_word(char *word) {
    int i = 0;
    while (word[i]!= '\0') {
        if (!isalpha(word[i])) {
            return false;
        }
        i++;
    }
    return true;
}

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int line_count = 0;
    int word_count = 0;
    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        line_count++;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            if (is_word(word)) {
                int i;
                for (i = 0; i < word_count; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == word_count) {
                    if (word_count >= MAX_WORDS) {
                        printf("Error: too many words.\n");
                        exit(1);
                    }
                    strcpy(words[word_count].word, word);
                    words[word_count].count = 1;
                    word_count++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, word_count, sizeof(Word), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}