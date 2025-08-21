//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word_t {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word1 = a;
    const struct word_t *word2 = b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_buffer[1000];
    char *word;
    int word_count = 0;
    struct word_t words[MAX_WORDS];
    int i;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        word = strtok(input_buffer, ",.?!;:");

        while (word!= NULL) {
            if (word_count >= MAX_WORDS) {
                printf("Exceeded maximum number of words: %d\n", MAX_WORDS);
                exit(1);
            }

            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            strcpy(words[word_count].word, word);
            words[word_count].frequency = 1;
            word_count++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, word_count, sizeof(struct word_t), compare_words);

    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    fclose(input_file);
    return 0;
}