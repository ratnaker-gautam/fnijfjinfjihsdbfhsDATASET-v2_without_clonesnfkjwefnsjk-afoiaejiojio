//Falcon-180B DATASET v1.0 Category: Data mining ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i = 0;
    struct word_count words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 100, file)) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            int found = 0;
            for (int k = 0; k < i; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (i == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[i].word, word);
                words[i].count = 1;
                i++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, i, sizeof(struct word_count), compare_words);

    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].count);
    }

    fclose(file);
    return 0;
}