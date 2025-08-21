//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_WORD_COUNT 1000

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_word(const void *a, const void *b) {
    const struct word_count *w1 = a;
    const struct word_count *w2 = b;

    return strcmp(w1->word, w2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file;
    char ch;
    char word[MAX_WORD_LEN] = {0};
    int word_count = 0;
    struct word_count word_array[MAX_WORD_COUNT];

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strncat(word, &ch, 1);
        } else if (word[0]!= '\0') {
            word[strlen(word) - 1] = '\0';

            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(word_array[i].word, word) == 0) {
                    word_array[i].count++;
                    break;
                }
            }

            if (i == word_count) {
                if (word_count >= MAX_WORD_COUNT) {
                    printf("Error: Too many unique words.\n");
                    fclose(file);
                    return 1;
                }

                strcpy(word_array[word_count].word, word);
                word_array[word_count].count = 1;
                word_count++;
            }

            word[0] = '\0';
        }
    }

    fclose(file);

    qsort(word_array, word_count, sizeof(struct word_count), compare_word);

    printf("Word\tFrequency\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s\t%d\n", word_array[i].word, word_array[i].count);
    }

    return 0;
}