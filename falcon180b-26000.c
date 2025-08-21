//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int compare_words(const void *a, const void *b) {
    const Word *word_a = a;
    const Word *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

void remove_duplicates(Word words[], int num_words) {
    qsort(words, num_words, sizeof(Word), compare_words);

    int i = 0;
    for (int j = 1; j < num_words; j++) {
        if (strcmp(words[i].word, words[j].word)!= 0) {
            i++;
            memcpy(&words[i], &words[j], sizeof(Word));
        }
    }
    num_words = i + 1;
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            int length = strlen(word);
            if (length > MAX_WORD_LENGTH - 1) {
                printf("Word is too long: %s\n", word);
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].length = length;

            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Reached maximum number of words.\n");
                return 1;
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    remove_duplicates(words, num_words);

    printf("Number of unique words: %d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }

    fclose(file);
    return 0;
}