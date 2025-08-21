//Falcon-180B DATASET v1.0 Category: Text processing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

char *words[MAX_WORDS];
int num_words;

void read_file(FILE *fp)
{
    char ch;
    int in_word = 0;
    char word[MAX_WORD_LEN];
    int word_len = 0;

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            if (!in_word) {
                in_word = 1;
                word[word_len++] = tolower(ch);
            } else {
                word[word_len++] = tolower(ch);
            }
        } else if (in_word) {
            in_word = 0;
            word[word_len] = '\0';
            if (num_words < MAX_WORDS) {
                words[num_words++] = strdup(word);
            }
        }
    }
}

void process_words(void)
{
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }
}

int main(int argc, char *argv[])
{
    FILE *fp;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    num_words = 0;
    read_file(fp);

    fclose(fp);

    if (num_words == 0) {
        printf("No words found in file\n");
        return 1;
    }

    process_words();

    for (i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return 0;
}