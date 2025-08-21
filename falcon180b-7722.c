//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
int is_word(char *word);
int count_words(char *filename);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    int num_words = count_words(argv[1]);
    printf("The file contains %d words.\n", num_words);

    return 0;
}

int is_word(char *word) {
    int len = strlen(word);
    if (len == 0 || len > MAX_WORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }

    return 1;
}

int count_words(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return -1;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (is_word(line + i)) {
                num_words++;
            }
            i++;
        }
    }

    fclose(fp);
    return num_words;
}