//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *word_a = a;
    const struct word_count *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            int word_length = strlen(word);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Word is too long.\n");
                break;
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;

            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}