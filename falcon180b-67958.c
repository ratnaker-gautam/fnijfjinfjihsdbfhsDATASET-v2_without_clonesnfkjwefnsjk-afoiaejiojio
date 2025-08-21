//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_strings);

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
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > 0 && isalpha(word[0])) {
                WordCount *found_word = NULL;
                for (int i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        found_word = &word_counts[i];
                        break;
                    }
                }

                if (found_word == NULL) {
                    if (num_words >= MAX_WORDS) {
                        printf("Too many unique words.\n");
                        fclose(file);
                        return 1;
                    }
                    found_word = &word_counts[num_words++];
                    strcpy(found_word->word, word);
                }

                found_word->count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    print_word_counts(word_counts, num_words);

    return 0;
}