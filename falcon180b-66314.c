//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

bool is_word(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isalnum(str[i])) {
            return false;
        }
        i++;
    }
    return true;
}

void tokenize(char *text, struct word_count *word_counts, int max_words) {
    char *token = strtok(text, ",.?!;:");
    int i = 0;
    while (token!= NULL && i < max_words) {
        if (is_word(token)) {
            strcpy(word_counts[i].word, token);
            word_counts[i].count = 1;
            i++;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

int main() {
    FILE *fp;
    char text[1000];
    struct word_count word_counts[MAX_WORDS];

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fgets(text, sizeof(text), fp);
    while (!feof(fp)) {
        tokenize(text, word_counts, MAX_WORDS);
        fgets(text, sizeof(text), fp);
    }

    fclose(fp);

    printf("Keyword\tCount\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}