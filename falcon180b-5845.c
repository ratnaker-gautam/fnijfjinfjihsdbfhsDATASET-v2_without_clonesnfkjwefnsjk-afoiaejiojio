//Falcon-180B DATASET v1.0 Category: Data mining ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 20

struct word_count {
    char word[WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;

    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[WORD_LENGTH];
    int i, j, k;
    struct word_count words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }

    while (fgets(line, 1000, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > WORD_LENGTH - 1) {
                token[WORD_LENGTH - 1] = '\0';
            }
            strcpy(word, token);
            for (j = 0; j < i; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == i) {
                strcpy(words[i].word, word);
                words[i].count++;
                i++;
                if (i >= MAX_WORDS) {
                    break;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, i, sizeof(struct word_count), compare_words);

    printf("Word\tCount\n");
    for (k = 0; k < i; k++) {
        printf("%s\t%d\n", words[k].word, words[k].count);
    }

    fclose(file);
    return 0;
}