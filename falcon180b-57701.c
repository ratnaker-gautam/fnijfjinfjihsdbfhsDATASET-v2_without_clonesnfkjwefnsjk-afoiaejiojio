//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *word_a = a;
    const WordCount *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORDS] = {0};
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                for (int i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }

                if (num_words < MAX_WORDS) {
                    strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    print_word_counts(word_counts, num_words);

    return 0;
}