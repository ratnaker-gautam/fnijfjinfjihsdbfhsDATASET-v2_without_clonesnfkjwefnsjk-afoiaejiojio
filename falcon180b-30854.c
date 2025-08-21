//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char *word;
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word *word_a = (struct word *)a;
    struct word *word_b = (struct word *)b;

    return strcmp(word_a->word, word_b->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[strcspn(word, " \t\n\r\f\v")] = '\0';

                int j;
                for (j = 0; j < num_words; j++) {
                    if (strcmp(word, words[j].word) == 0) {
                        words[j].frequency++;
                        break;
                    }
                }

                if (j == num_words) {
                    words[num_words].word = strdup(word);
                    words[num_words].frequency = 1;
                    num_words++;
                }
            }

            i++;
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word), compare_words);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}