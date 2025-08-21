//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[100];
    char *token;
    struct word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("spam.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, " ");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file.\n");
                return 1;
            }

            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word is too long.\n");
                return 1;
            }

            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}