//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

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
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            strcpy(word, token);
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    printf("Word Count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}