//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_info {
    char word[MAX_WORD_LEN];
    int count;
};

void load_words(struct word_info words[]) {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *word;
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: cannot open words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, " \n");
        while (word!= NULL) {
            strcpy(words[i].word, word);
            words[i].count = 0;
            i++;
            if (i >= MAX_WORDS) {
                printf("Error: too many words\n");
                exit(1);
            }
            word = strtok(NULL, " \n");
        }
    }

    fclose(fp);
}

void analyze_text(struct word_info words[], char text[]) {
    char *token;
    int i;

    token = strtok(text, " \n\t\r\f");
    while (token!= NULL) {
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i >= MAX_WORDS) {
            printf("Error: too many words\n");
            exit(1);
        }
        token = strtok(NULL, " \n\t\r\f");
    }
}

void print_results(struct word_info words[]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    struct word_info words[MAX_WORDS];
    char text[MAX_WORD_LEN * 100];

    load_words(words);

    printf("Enter text to analyze:\n");
    fgets(text, MAX_WORD_LEN * 100, stdin);

    analyze_text(words, text);

    print_results(words);

    return 0;
}