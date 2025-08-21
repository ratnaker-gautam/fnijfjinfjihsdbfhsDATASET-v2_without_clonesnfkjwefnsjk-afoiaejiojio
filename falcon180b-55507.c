//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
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
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LEN];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words (%d) reached.\n", MAX_WORDS);
                break;
            }

            int len = strlen(token);
            if (len > MAX_WORD_LEN) {
                printf("Word '%s' is too long (max %d characters).\n", token, MAX_WORD_LEN);
                continue;
            }

            int i;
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

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}