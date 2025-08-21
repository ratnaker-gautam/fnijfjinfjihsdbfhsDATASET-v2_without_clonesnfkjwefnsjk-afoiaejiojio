//Falcon-180B DATASET v1.0 Category: Educational ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct word_count {
    char word[50];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[50];
    int i = 0;
    struct word_count words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(word, token);
            for (int j = 0; j < strlen(word); j++) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                }
            }
            strcpy(words[i].word, word);
            words[i].count = 1;
            i++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, i, sizeof(struct word_count), compare);

    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].count);
    }

    fclose(file);
    return 0;
}