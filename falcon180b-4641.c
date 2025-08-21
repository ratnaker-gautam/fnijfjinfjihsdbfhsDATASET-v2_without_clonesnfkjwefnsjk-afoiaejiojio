//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

struct word {
    char *str;
    int len;
};

struct word *new_word(char *str) {
    struct word *w = (struct word *)malloc(sizeof(struct word));
    w->str = strdup(str);
    w->len = strlen(str);
    return w;
}

void delete_word(struct word *w) {
    free(w->str);
    free(w);
}

int cmp_len(const void *a, const void *b) {
    struct word *w1 = *(struct word **)a;
    struct word *w2 = *(struct word **)b;
    return w2->len - w1->len;
}

int cmp_str(const void *a, const void *b) {
    struct word *w1 = *(struct word **)a;
    struct word *w2 = *(struct word **)b;
    return strcmp(w1->str, w2->str);
}

int main() {
    FILE *fp;
    char line[MAX_SIZE];
    char *word;
    struct word *words = NULL;
    int n = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_SIZE, fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            struct word *w = new_word(word);
            words = (struct word *)realloc(words, sizeof(struct word) * ++n);
            words[n-1] = *w;
            delete_word(w);
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    qsort(words, n, sizeof(struct word), cmp_len);

    for (int i = 0; i < n; i++) {
        printf("%s\n", words[i].str);
    }

    free(words);

    return 0;
}