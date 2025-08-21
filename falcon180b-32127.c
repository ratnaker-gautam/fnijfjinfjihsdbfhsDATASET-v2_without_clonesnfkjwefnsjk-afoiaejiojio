//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: accurate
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

void read_file(FILE *fp, struct word *words, int *num_words) {
    char ch;
    int i = 0;
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[0] = tolower(ch);
            int j = 1;
            while ((ch = fgetc(fp))!= EOF && isalnum(ch)) {
                if (j >= MAX_WORD_LENGTH - 1) {
                    break;
                }
                words[i].word[j] = tolower(ch);
                j++;
            }
            words[i].word[j] = '\0';
            words[i].count = 1;
            i++;
        }
    }
    *num_words = i;
}

void analyze_sentiment(struct word *words, int num_words, char *filename) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, "happy") == 0) {
            printf("%s contains the word 'happy'\n", filename);
        } else if (strcmp(words[i].word, "sad") == 0) {
            printf("%s contains the word'sad'\n", filename);
        } else if (strcmp(words[i].word, "angry") == 0) {
            printf("%s contains the word 'angry'\n", filename);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    int num_words = 0;
    struct word words[MAX_WORDS];
    read_file(fp, words, &num_words);

    analyze_sentiment(words, num_words, argv[1]);

    fclose(fp);
    return 0;
}