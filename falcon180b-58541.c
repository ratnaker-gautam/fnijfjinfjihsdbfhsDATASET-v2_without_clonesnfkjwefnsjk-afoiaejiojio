//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    struct word words[MAX_WORDS];
    int word_count = 0;
    int total_words = 0;

    char ch;
    char word[MAX_WORD_LENGTH];
    int i = 0;

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
            word[i] = '\0';
            total_words++;

            for (int j = 0; j < word_count; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (word_count < MAX_WORDS) {
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }
        } else {
            i = 0;
        }
    }

    fclose(fp);

    printf("Total words: %d\n", total_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}