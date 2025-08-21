//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char *filename;
    char line[256];
    char *token;
    struct word_count *word_table = NULL;
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return 1;
    }

    // Build the word table
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                return 1;
            }
            strncpy(word_table[num_words].word, token, MAX_WORD_LEN);
            word_table[num_words].word[MAX_WORD_LEN - 1] = '\0';
            word_table[num_words].count = 0;
            num_words++;
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                return 1;
            }
        }
    }

    // Count the words
    rewind(fp);
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_table[i].word, token) == 0) {
                    word_table[i].count++;
                    break;
                }
            }
        }
    }

    // Print the word table
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_table[i].word, word_table[i].count);
    }

    return 0;
}