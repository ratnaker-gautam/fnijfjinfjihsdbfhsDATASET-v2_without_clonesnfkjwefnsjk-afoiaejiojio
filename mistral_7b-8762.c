//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define MAX_WORD 512
#define MAX_LINE 1024

typedef struct {
    char word[MAX_WORD];
    int len;
} TWord;

void process_line(char *line, TWord *words, int *num_words) {
    int pos = 0, i = 0;
    char *token;

    token = strtok(line, " \t\r\n,;.");
    while (token != NULL) {
        strcpy(words[i].word, token);
        words[i].len = strlen(token);
        i++;

        if (i >= *num_words) {
            *num_words += 16;
            words = (TWord *)realloc(words, (*num_words) * sizeof(TWord));
        }

        token = strtok(NULL, " \t\r\n,;.");
    }
    words[i].word[0] = '\0';
}

void print_words(TWord *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (words[i].len > 0) {
            printf("%.*s ", words[i].len, words[i].word);
        }
    }
    printf("\n");
}

void capitalize_first_letter(char *str) {
    if (str[0] >= 'a' && str[0] <= 'z') {
        str[0] -= 32;
    }
}

int main(int argc, char **argv) {
    char line[MAX_LINE];
    TWord words[1];
    int num_words = 1;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE, fp) != NULL) {
        process_line(line, words, &num_words);
        capitalize_first_letter(words[0].word);
        print_words(words, num_words);

        for (int i = 1; i < num_words; i++) {
            capitalize_first_letter(words[i].word);
        }

        num_words = 1;
    }

    fclose(fp);

    free(words);

    return 0;
}