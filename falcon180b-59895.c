//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *word_a = (WordCount *)a;
    WordCount *word_b = (WordCount *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH + 1];
    char word[MAX_WORD_LENGTH + 1];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i = 0;
    int j;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, input_file)!= NULL) {
        i = 0;
        while ((word[i] = toupper(line[i]))!= '\0') {
            if (isalpha(word[i])) {
                i++;
            } else {
                word[i] = '\0';
            }
        }

        if (strlen(word) > 0) {
            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (j == num_words) {
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Error: Maximum number of words exceeded.\n");
                    exit(1);
                }

                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    fclose(input_file);

    qsort(words, num_words, sizeof(WordCount), compare);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}