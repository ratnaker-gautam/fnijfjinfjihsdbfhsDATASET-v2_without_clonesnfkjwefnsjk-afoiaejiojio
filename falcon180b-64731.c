//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word_frequency *word_a = (struct word_frequency *)a;
    struct word_frequency *word_b = (struct word_frequency *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    struct word_frequency words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                word[0] = tolower(line[i]);
                j = 0;
                while (line[i]!= '\0' && isalnum(line[i])) {
                    if (isalpha(line[i])) {
                        word[j++] = tolower(line[i]);
                    }
                    i++;
                }
                word[j] = '\0';

                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].frequency++;
                        break;
                    }
                }

                if (k == MAX_WORDS) {
                    strcpy(words[j].word, word);
                    words[j].frequency = 1;
                    j++;
                }
            }
            i++;
        }
    }

    qsort(words, MAX_WORDS, sizeof(struct word_frequency), compare_words);

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }

    fclose(file);
    return 0;
}