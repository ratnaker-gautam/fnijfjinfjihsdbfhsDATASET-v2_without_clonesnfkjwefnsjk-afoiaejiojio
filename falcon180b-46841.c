//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

struct word {
    char *text;
    int freq;
};

struct resume {
    struct word *words;
    int num_words;
};

void add_word(struct resume *r, char *word) {
    int i, j;
    for (i = 0; i < r->num_words; i++) {
        if (strcmp(r->words[i].text, word) == 0) {
            r->words[i].freq++;
            return;
        }
    }
    if (r->num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    r->words = realloc(r->words, sizeof(struct word) * (r->num_words + 1));
    r->words[r->num_words].text = strdup(word);
    r->words[r->num_words].freq = 1;
    r->num_words++;
}

void print_resume(struct resume *r) {
    int i;
    for (i = 0; i < r->num_words; i++) {
        printf("%s: %d\n", r->words[i].text, r->words[i].freq);
    }
}

int main() {
    struct resume r = {0};
    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, stdin)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            add_word(&r, word);
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }
    print_resume(&r);
    return 0;
}