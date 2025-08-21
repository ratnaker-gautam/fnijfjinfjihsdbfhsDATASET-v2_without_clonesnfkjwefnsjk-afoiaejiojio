//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} words[MAX_WORDS];

int compare_words(const void *a, const void *b) {
    const struct word_count *w1 = a;
    const struct word_count *w2 = b;

    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *input_file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }
            strcpy(word, token);
            struct word_count *found_word = NULL;
            found_word = bsearch(&word, words, MAX_WORDS, sizeof(struct word_count), compare_words);
            if (found_word == NULL) {
                if (word_count >= MAX_WORDS) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            } else {
                found_word->count++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, word_count, sizeof(struct word_count), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(input_file);
    return 0;
}