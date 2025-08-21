//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

char *words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words\n");
        exit(1);
    }
    words[num_words++] = strdup(word);
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_words() {
    qsort(words, num_words, sizeof(char *), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }
}

int main() {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, stdin))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_words();

    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }
    return 0;
}