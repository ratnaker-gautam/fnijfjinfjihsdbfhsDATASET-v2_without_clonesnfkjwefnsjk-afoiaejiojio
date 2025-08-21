//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    struct word_count word_counts[MAX_WORD_COUNT];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORD_COUNT) {
                printf("Error: too many words in file\n");
                fclose(file);
                return 1;
            }

            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                printf("Error: word '%s' is too long\n", word);
                fclose(file);
                return 1;
            }

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}