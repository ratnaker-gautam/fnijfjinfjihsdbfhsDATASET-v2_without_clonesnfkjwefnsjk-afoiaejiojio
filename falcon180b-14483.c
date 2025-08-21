//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *)a;
    struct word_count *word_b = (struct word_count *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LENGTH) {
                    word[j] = tolower(line[i]);
                    i++;
                    j++;
                }
                word[j] = '\0';
                for (k = 0; k < num_words; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (k == num_words) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            } else {
                i++;
            }
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}