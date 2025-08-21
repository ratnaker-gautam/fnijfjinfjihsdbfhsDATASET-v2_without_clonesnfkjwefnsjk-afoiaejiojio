//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_SIZE 50

struct word_count {
    char word[MAX_WORD_SIZE];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *)a;
    struct word_count *word_b = (struct word_count *)b;

    return strcmp(word_a->word, word_b->word);
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_line[1000];
    char *word;
    char *delimiter = " \t\n\r\f";
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(input_line, sizeof(input_line), input_file)!= NULL) {
        word = strtok(input_line, delimiter);
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file.\n");
                fclose(input_file);
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;

            num_words++;

            word = strtok(NULL, delimiter);
        }
    }

    fclose(input_file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}