//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH];
    int word_length = 0;
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[word_length++] = tolower(ch);
        } else {
            if (word_length > 0) {
                word[word_length] = '\0';
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    if (num_words >= MAX_WORDS) {
                        printf("Error: too many unique words\n");
                        fclose(fp);
                        return 1;
                    }
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
                word_length = 0;
            }
        }
    }

    if (word_length > 0) {
        word[word_length] = '\0';
        for (i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many unique words\n");
                fclose(fp);
                return 1;
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}