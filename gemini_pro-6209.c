//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct WordCount {
    char *word;
    int count;
} WordCount;

WordCount *wc_new(char *word) {
    WordCount *wc = malloc(sizeof(WordCount));
    wc->word = strdup(word);
    wc->count = 1;
    return wc;
}

void wc_free(WordCount *wc) {
    free(wc->word);
    free(wc);
}

int wc_cmp(const void *a, const void *b) {
    WordCount *wa = (WordCount *)a;
    WordCount *wb = (WordCount *)b;
    return strcmp(wa->word, wb->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    WordCount *wc_list = NULL;
    int wc_count = 0;

    while ((nread = getline(&line, &len, fp)) != -1) {
        char *word = strtok(line, " ");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < wc_count; i++) {
                if (strcmp(wc_list[i].word, word) == 0) {
                    wc_list[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                wc_list = realloc(wc_list, (wc_count + 1) * sizeof(WordCount));
                wc_list[wc_count++] = *wc_new(word);
            }
            word = strtok(NULL, " ");
        }
    }

    qsort(wc_list, wc_count, sizeof(WordCount), wc_cmp);

    for (int i = 0; i < wc_count; i++) {
        printf("%s: %d\n", wc_list[i].word, wc_list[i].count);
        wc_free(&wc_list[i]);
    }

    free(wc_list);
    free(line);
    fclose(fp);

    return EXIT_SUCCESS;
}