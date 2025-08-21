//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_word(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_count(WordCount *word_count, int num_words) {
    qsort(word_count, num_words, sizeof(WordCount), compare_word);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_count[i].word, word_count[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LEN];
    int num_words = 0;
    WordCount word_count[1000];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            int index = 0;

            while (word_count[index].word[0]!= '\0') {
                if (strcmp(word, word_count[index].word) == 0) {
                    word_count[index].count++;
                    break;
                }
                index++;
            }

            if (word_count[index].word[0] == '\0') {
                strcpy(word_count[index].word, word);
                word_count[index].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    print_word_count(word_count, num_words);

    return 0;
}