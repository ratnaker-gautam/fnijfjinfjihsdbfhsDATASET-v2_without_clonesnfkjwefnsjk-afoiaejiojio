//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word *word1 = a;
    const struct word *word2 = b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char line[1000];
    char *token;
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        token = strtok(line, ",.!?;:");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }

            if (strlen(token) >= MAX_WORD_LENGTH) {
                printf("Word is too long.\n");
                exit(1);
            }

            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(input_file);

    qsort(words, num_words, sizeof(struct word), compare_words);

    for (i = 0; i < num_words; i++) {
        if (words[i].count >= 3) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}