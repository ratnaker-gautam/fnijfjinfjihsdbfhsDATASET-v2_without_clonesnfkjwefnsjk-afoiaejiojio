//Falcon-180B DATASET v1.0 Category: Educational ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word *word1 = (struct word *)a;
    struct word *word2 = (struct word *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    int word_count = 0;
    struct word words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (word_count >= MAX_WORDS) {
                printf("Exceeded maximum number of words.\n");
                exit(1);
            }

            int length = strlen(token);

            if (length > MAX_WORD_LENGTH) {
                printf("Word too long: %s\n", token);
                exit(1);
            }

            strcpy(words[word_count].word, token);
            words[word_count].frequency = 1;

            word_count++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, word_count, sizeof(struct word), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}