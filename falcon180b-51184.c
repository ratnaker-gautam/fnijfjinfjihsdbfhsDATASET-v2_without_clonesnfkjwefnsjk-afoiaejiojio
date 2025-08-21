//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 200
#define MAX_LINE_LEN 80
#define MAX_WORD_LEN 20

char *words[MAX_WORDS];
int num_words;

void read_words(char *filename) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *word;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: too many words in file %s\n", filename);
                exit(1);
            }
            words[i] = strdup(word);
            i++;
            word = strtok(NULL, " ");
        }
    }
    num_words = i;

    fclose(fp);
}

void print_pattern() {
    int i, j;
    char *word;

    for (i = 0; i < num_words; i++) {
        word = words[i];
        for (j = 0; j < strlen(word); j++) {
            printf("%c", tolower(word[j]));
        }
        printf(" ");
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_words(argv[1]);
    printf("The quick brown fox jumps over the lazy dog.\n");
    print_pattern();

    return 0;
}