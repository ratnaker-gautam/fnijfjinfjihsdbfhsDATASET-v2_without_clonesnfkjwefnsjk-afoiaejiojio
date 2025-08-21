//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define MAX_WORDS 100

typedef struct {
    char word[MAX_CHAR];
    int count;
} word_t;

void process_line(char line[], word_t words[]) {
    int i = 0, j = 0;
    char word[MAX_CHAR] = {0};

    for (; i < strlen(line) && j < MAX_WORDS; i++) {
        if (isspace((unsigned char)line[i])) {
            if (words[j].count > 0) {
                words[j].count++;
            } else {
                strcpy(words[j].word, word);
                j++;
                memset(word, 0, MAX_CHAR);
            }
        } else {
            if (strlen(word) < MAX_CHAR - 1) {
                word[strlen(word)] = line[i];
            }
        }
    }

    if (strlen(word) > 0) {
        strcpy(words[j].word, word);
        words[j++].count = 1;
    }
}

void print_table(word_t words[]) {
    int i, j, len;

    printf("\\begin{tabular}{|m{%dcm}|r|}\n", MAX_CHAR / 10);
    printf("\\hline\n");
    printf("\\textbf{Word} & \\textbf{Frequency}\\\\ \\hline\n");

    for (i = 0; i < j; i++) {
        len = strlen(words[i].word);
        printf("\\multirow{%d}{%dcm}{%s} & %d \\\\\\ \\hline\n", words[i].count, len / 10, words[i].word, words[i].count);
    }

    printf("\\end{tabular}\n");
}

int main() {
    char line[MAX_CHAR] = {0};
    word_t words[MAX_WORDS] = {0};

    while (fgets(line, MAX_CHAR, stdin) != NULL) {
        process_line(line, words);
    }

    print_table(words);

    return 0;
}